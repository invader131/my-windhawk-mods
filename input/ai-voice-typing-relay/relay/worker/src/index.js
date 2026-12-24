// AI Voice Typing relay — Cloudflare Worker.
//
// The Windhawk mod "AI Voice Typing (relay)" (local fork) sends its provider
// requests here instead of directly to the providers, so the PC never contacts
// blocked hosts from a restricted IP.
//
// Route (RELAY_TOKEN is required; deploy with:
//   wrangler deploy --var RELAY_TOKEN:<long-random-string>):
//   https://<worker>/<RELAY_TOKEN>/<upstream-host>/<path>?<query>
//
// Examples:
//   /<token>/api.groq.com/openai/v1/audio/transcriptions
//   /<token>/generativelanguage.googleapis.com/v1beta/openai/chat/completions
//
// Only the provider hosts below are reachable. The request's own Authorization
// header (the API key kept, DPAPI-encrypted, by the mod) is forwarded as-is;
// this Worker stores no API keys and logs no headers or bodies.

const ALLOWED_HOSTS = new Set([
  "api.groq.com",
  "generativelanguage.googleapis.com",
  "openrouter.ai",
  "api.mistral.ai",
  "api.openai.com",
]);

// Only what the providers need (plus OpenRouter's optional attribution).
const FORWARD_REQUEST_HEADERS = new Set([
  "authorization",
  "content-type",
  "accept",
  "http-referer",
  "x-title",
  "x-goog-api-key",
]);

// Headers that only describe the upstream connection or would break a
// re-created response.
const DROP_RESPONSE_HEADERS = new Set([
  "content-encoding",
  "content-length",
  "transfer-encoding",
  "connection",
  "keep-alive",
  "set-cookie",
]);

export default {
  async fetch(request, env = {}) {
    // Fail closed: without a token the Worker would be an open proxy to the
    // provider hosts for anyone who finds its URL.
    const token = typeof env.RELAY_TOKEN === "string" ? env.RELAY_TOKEN : "";
    if (!token) {
      return jsonError(503, "relay: RELAY_TOKEN is not configured");
    }

    const method = request.method;
    if (method !== "POST" && method !== "GET" && method !== "HEAD") {
      return jsonError(405, "relay: method not allowed");
    }

    const incoming = new URL(request.url);
    const segments = incoming.pathname.split("/").filter(Boolean);
    if (segments[0] !== token) {
      return jsonError(404, "relay: not found");
    }
    const host = segments[1];
    if (!host || !ALLOWED_HOSTS.has(host)) {
      return jsonError(400, "relay: upstream host not allowed");
    }

    // https://<upstream-host>/<path>?<query> (everything after the host).
    const target =
      "https://" + host + "/" + segments.slice(2).join("/") + incoming.search;

    const headers = new Headers();
    headers.set("accept-encoding", "identity");
    for (const [name, value] of request.headers) {
      if (FORWARD_REQUEST_HEADERS.has(name.toLowerCase())) {
        headers.set(name, value);
      }
    }

    const hasBody = method !== "GET" && method !== "HEAD";
    let upstream;
    try {
      upstream = await fetch(target, {
        method,
        headers,
        body: hasBody ? request.body : undefined,
        redirect: "manual",
      });
    } catch {
      return jsonError(502, "relay: upstream fetch failed");
    }

    const responseHeaders = new Headers();
    for (const [name, value] of upstream.headers) {
      if (!DROP_RESPONSE_HEADERS.has(name.toLowerCase())) {
        responseHeaders.set(name, value);
      }
    }

    return new Response(upstream.body, {
      status: upstream.status,
      statusText: upstream.statusText,
      headers: responseHeaders,
    });
  },
};

function jsonError(status, message) {
  return new Response(JSON.stringify({ error: { message } }), {
    status,
    headers: { "content-type": "application/json" },
  });
}
