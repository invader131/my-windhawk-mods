import assert from "node:assert/strict";
import worker from "./src/index.js";

const TOKEN = "test-token-0123456789";
const calls = [];
const realFetch = globalThis.fetch;

function mockFetch(handler) {
  return async (url, init) => {
    const entry = { url, init, bodyText: undefined };
    if (init.body !== undefined && init.body !== null) {
      entry.bodyText =
        typeof init.body === "string"
          ? init.body
          : await new Response(init.body).text();
    }
    calls.push(entry);
    return handler(url, init);
  };
}

const json = (body, status = 200, headers = {}) =>
  new Response(JSON.stringify(body), {
    status,
    headers: { "content-type": "application/json", ...headers },
  });

async function run() {
  // 0. RELAY_TOKEN missing -> fail closed (no upstream call).
  globalThis.fetch = mockFetch(() => json({ ok: true }));
  for (const env of [{}, { RELAY_TOKEN: "" }, { RELAY_TOKEN: 5 }]) {
    const res = await worker.fetch(
      new Request("https://relay.example/api.groq.com/openai/v1/models"),
      env,
    );
    assert.equal(res.status, 503);
    assert.match((await res.json()).error.message, /RELAY_TOKEN/);
  }
  assert.equal(calls.length, 0);

  // 1. POST with token: provider path, query, body and allowed headers go
  // through; upstream response headers are filtered but the useful ones stay.
  globalThis.fetch = mockFetch(
    () =>
      json({ text: "hello" }, 200, {
        "content-encoding": "gzip",
        "content-length": "999",
        "set-cookie": "a=b",
        "x-ratelimit-remaining-requests": "19",
        "retry-after": "3",
        "x-groq-region": "dls",
      }),
  );
  const body = "audio-bytes";
  const res = await worker.fetch(
    new Request(`https://relay.example/${TOKEN}/api.groq.com/openai/v1/audio/transcriptions?x=1`, {
      method: "POST",
      headers: {
        authorization: "Bearer test-key",
        "content-type": "multipart/form-data; boundary=xyz",
        "x-unknown": "drop-me",
      },
      body,
    }),
    { RELAY_TOKEN: TOKEN },
  );
  assert.equal(calls.length, 1);
  assert.equal(
    calls[0].url,
    "https://api.groq.com/openai/v1/audio/transcriptions?x=1",
  );
  assert.equal(calls[0].init.method, "POST");
  assert.equal(calls[0].bodyText, body);
  assert.equal(calls[0].init.redirect, "manual");
  assert.equal(calls[0].init.headers.get("authorization"), "Bearer test-key");
  assert.equal(
    calls[0].init.headers.get("content-type"),
    "multipart/form-data; boundary=xyz",
  );
  assert.equal(calls[0].init.headers.get("accept-encoding"), "identity");
  assert.equal(calls[0].init.headers.get("x-unknown"), null);
  assert.equal(res.status, 200);
  assert.equal(res.headers.get("content-type"), "application/json");
  assert.equal(res.headers.get("content-encoding"), null);
  assert.equal(res.headers.get("content-length"), null);
  assert.equal(res.headers.get("set-cookie"), null);
  assert.equal(res.headers.get("x-ratelimit-remaining-requests"), "19");
  assert.equal(res.headers.get("retry-after"), "3");
  assert.equal(res.headers.get("x-groq-region"), "dls");
  assert.equal(await res.text(), JSON.stringify({ text: "hello" }));

  // 2. Wrong or missing token -> 404, no upstream call.
  calls.length = 0;
  globalThis.fetch = mockFetch(() => json({ ok: true }));
  for (const path of [
    "/api.groq.com/openai/v1/models",
    "/wrong-token/api.groq.com/openai/v1/models",
    "/",
  ]) {
    const denied = await worker.fetch(
      new Request("https://relay.example" + path),
      { RELAY_TOKEN: TOKEN },
    );
    assert.equal(denied.status, 404);
  }
  assert.equal(calls.length, 0);

  // 3. Gemini chat (POST JSON body) and OpenRouter attribution headers.
  calls.length = 0;
  globalThis.fetch = mockFetch(() => json({ choices: [] }, 200));
  const geminiBody = JSON.stringify({ model: "gemini-2.0-flash", messages: [] });
  await worker.fetch(
    new Request(
      `https://relay.example/${TOKEN}/generativelanguage.googleapis.com/v1beta/openai/chat/completions`,
      {
        method: "POST",
        headers: { authorization: "Bearer g", "content-type": "application/json" },
        body: geminiBody,
      },
    ),
    { RELAY_TOKEN: TOKEN },
  );
  assert.equal(
    calls[0].url,
    "https://generativelanguage.googleapis.com/v1beta/openai/chat/completions",
  );
  assert.equal(calls[0].bodyText, geminiBody);

  calls.length = 0;
  await worker.fetch(
    new Request(`https://relay.example/${TOKEN}/openrouter.ai/api/v1/chat/completions`, {
      method: "POST",
      headers: {
        authorization: "Bearer or",
        "content-type": "application/json",
        "http-referer": "https://windhawk.net/mods/ai-voice-typing",
        "x-title": "AI Voice Typing",
      },
      body: "{}",
    }),
    { RELAY_TOKEN: TOKEN },
  );
  assert.equal(calls[0].url, "https://openrouter.ai/api/v1/chat/completions");
  assert.equal(
    calls[0].init.headers.get("http-referer"),
    "https://windhawk.net/mods/ai-voice-typing",
  );
  assert.equal(calls[0].init.headers.get("x-title"), "AI Voice Typing");

  // 4. Upstream error statuses pass through with their JSON body.
  calls.length = 0;
  globalThis.fetch = mockFetch(() =>
    json({ error: { message: "Invalid API Key" } }, 401),
  );
  const unauth = await worker.fetch(
    new Request(`https://relay.example/${TOKEN}/api.groq.com/openai/v1/models`),
    { RELAY_TOKEN: TOKEN },
  );
  assert.equal(unauth.status, 401);
  assert.equal((await unauth.json()).error.message, "Invalid API Key");

  // 5. Unknown host (with a valid token) rejected, no upstream call.
  calls.length = 0;
  const badHost = await worker.fetch(
    new Request(`https://relay.example/${TOKEN}/evil.example/steal`),
    { RELAY_TOKEN: TOKEN },
  );
  assert.equal(badHost.status, 400);
  assert.equal(calls.length, 0);

  // 6. Disallowed method rejected before touching the network.
  calls.length = 0;
  for (const method of ["PUT", "DELETE", "OPTIONS", "PATCH"]) {
    const put = await worker.fetch(
      new Request(`https://relay.example/${TOKEN}/api.groq.com/openai/v1/models`, {
        method,
      }),
      { RELAY_TOKEN: TOKEN },
    );
    assert.equal(put.status, 405);
  }
  assert.equal(calls.length, 0);

  // 7. Upstream fetch failure -> 502, generic message (no internal details).
  calls.length = 0;
  globalThis.fetch = mockFetch(() => {
    throw new Error("connect ECONNREFUSED 1.2.3.4:443");
  });
  const failed = await worker.fetch(
    new Request(`https://relay.example/${TOKEN}/api.groq.com/openai/v1/models`),
    { RELAY_TOKEN: TOKEN },
  );
  assert.equal(failed.status, 502);
  const failedText = await failed.text();
  assert.match(failedText, /upstream fetch failed/);
  assert.ok(!failedText.includes("ECONNREFUSED"));

  // 8. GET/HEAD have no body; GET forwards Auth header and query string.
  calls.length = 0;
  globalThis.fetch = mockFetch(() => json({ data: [] }, 200));
  const get = await worker.fetch(
    new Request(`https://relay.example/${TOKEN}/api.groq.com/openai/v1/models?x=1`, {
      headers: { authorization: "Bearer k" },
    }),
    { RELAY_TOKEN: TOKEN },
  );
  assert.equal(get.status, 200);
  assert.equal(calls[0].url, "https://api.groq.com/openai/v1/models?x=1");
  assert.equal(calls[0].init.method, "GET");
  assert.equal(calls[0].init.body, undefined);
  assert.equal(calls[0].init.headers.get("authorization"), "Bearer k");

  console.log("worker tests: all passed");
}

run()
  .catch((err) => {
    console.error(err);
    process.exitCode = 1;
  })
  .finally(() => {
    globalThis.fetch = realFetch;
  });
