# AI Voice Typing — relay fork + Cloudflare Worker

Makes the Windhawk mod **AI Voice Typing** work from a country where the
providers are blocked **without a VPN**: the mod's requests go to a tiny
Cloudflare Worker you own, which forwards them to Gemini / Mistral / OpenRouter
/ Groq / OpenAI.

**Which providers work from a restricted country (verified with the real keys
through the deployed Worker):**

| Provider | Direct from a restricted country | Through the Worker |
| --- | --- | --- |
| Google Gemini (speech **and** text) | `400 User location is not supported for the API use` | **works** (`200`) |
| Groq | `403 Forbidden` | `403 Forbidden` — see below |
| OpenAI | `403` unsupported country | `403` (same reason) |
| Mistral / OpenRouter | works | works |

Groq and OpenAI sit behind Cloudflare themselves, and Cloudflare forwards the
visitor's country (`CF-IPCountry: <country code>`) on a Worker's subrequest to
a Cloudflare-fronted host. So a Cloudflare Worker **cannot** unblock them from
a restricted country (overriding the header does not help; raw sockets cannot
reach Cloudflare-fronted hosts either). The fork keeps the stored provider order by
default — **Groq first, Gemini as the backup** the mod falls back to when Groq
returns its `403`; each dictation therefore spends one failed Groq round-trip
before Gemini answers. If you would rather skip that attempt, run the installer
with `-GeminiFirst` (or reorder the providers in the mod's Providers page). The
Groq/OpenAI keys stay stored and work when you are outside that country (e.g.
over a VPN, or through a non-Cloudflare relay later, see the last section).

Nothing runs on the PC in the background: the Worker is serverless (free plan,
no card, 100,000 requests/day; idle costs nothing), your provider keys stay
DPAPI-encrypted in Windhawk's registry storage, and the Worker stores no keys —
it only forwards the `Authorization` header the mod already sends.

## Files

| Path | What it is |
| --- | --- |
| `worker/src/index.js` | Cloudflare Worker: forwards `GET/POST/HEAD` to the allowlisted provider hosts |
| `worker/wrangler.toml`, `worker/package.json` | Worker config (plain ES module, no dependencies) |
| `worker/test.mjs` | Node unit tests for the Worker (`node worker\test.mjs`) |
| `worker/Deploy-Worker.ps1` | one-shot deploy helper (installs wrangler, logs in, deploys with a random `RELAY_TOKEN`, prints the relay URL) |
| `mod/ai-voice-typing.wh.cpp` | fork of the store mod `ai-voice-typing` v1.0.0, `@id ai-voice-typing-relay` |
| `mod/Install-VoiceRelayMod.ps1` | elevated installer: installs + compiles the fork, copies config/keys from the store mod, optionally writes `-RelayUrl`, disables the store mod, restarts Windhawk |
| `mod/Uninstall-VoiceRelayMod.ps1` | elevated rollback: removes the fork, re-enables the store mod, restarts Windhawk |

## 1. Deploy the Worker (once, needs a free Cloudflare account)

```powershell
powershell -ExecutionPolicy Bypass -File .\worker\Deploy-Worker.ps1
```

It opens the browser for Cloudflare sign-in / "Allow" (`wrangler login`), then
deploys and prints:

```
Worker URL : https://ai-voice-typing-relay.<your-subdomain>.workers.dev
Relay URL  : https://ai-voice-typing-relay.<your-subdomain>.workers.dev/<random-token>
```

The token in the path (`RELAY_TOKEN`, passed with `--var` at deploy time) keeps
the relay private: requests without it get `404`, and a Worker without
`RELAY_TOKEN` configured answers `503` and forwards nothing. `deploy-info.json`
next to this README keeps the URL/token locally (do not publish that file).

<details>
<summary>Manual deploy (if you prefer the raw Wrangler commands)</summary>

```powershell
cd worker
npx wrangler login
npx wrangler deploy --var RELAY_TOKEN:<a-long-random-string>
```

On this machine `npx wrangler` failed because npm skipped Wrangler's optional
`@cloudflare/workerd-windows-64` package inside the npx cache; installing
`wrangler@4` and `@cloudflare/workerd-windows-64` into a normal folder worked
(that is what `Deploy-Worker.ps1` does under `%TEMP%\opencode\wrangler-tool`).

Quick check without deploying: `wrangler deploy --dry-run` bundles and validates
the Worker (already verified: 2.62 KiB upload, 1.05 KiB gzip, no bindings).
</details>

## 2. Install the mod fork (once, elevated PowerShell)

```powershell
powershell -ExecutionPolicy Bypass -File .\mod\Install-VoiceRelayMod.ps1 `
    -RelayUrl "https://ai-voice-typing-relay.<your-subdomain>.workers.dev/<random-token>"
```

(or omit `-RelayUrl` and paste the URL later into the mod's **Providers → Relay
URL** box). `-RelayUrl` must be exactly `<worker-url>/<token>` — a single path
segment; the installer rejects a URL with extra segments (a doubled token breaks
the Worker route).

The installer:

1. backs up the existing fork source / registry key to `mod\backup-<timestamp>\`;
2. runs `windhawk-cli mod install --file ai-voice-typing.wh.cpp --yes` and
   `windhawk-cli mod compile local@ai-voice-typing-relay`;
3. copies `config_<SID>` and the DPAPI-encrypted key values (`groqKey_<SID>`,
   `key_gemini_<SID>`, …) from `HKLM\SOFTWARE\Windhawk\Engine\ModsWritable\ai-voice-typing\LocalStorage`
   to `…\ModsWritable\local@ai-voice-typing-relay\LocalStorage` (existing keys
   are never removed; the store `config_<SID>` is the source of truth and
   **overwrites** a fork config, because Windhawk can auto-load a fresh local
   mod and write its defaults before this step — pass `-KeepForkConfig` to keep
   a fork config as-is; the DPAPI entropy `ai-voice-typing/<provider>` does not
   depend on the mod id, so the blobs decrypt unchanged);
4. copies the store mod's `Settings` subkey (e.g. `showTrayIcon=1`) to
   `HKLM\SOFTWARE\Windhawk\Engine\Mods\local@ai-voice-typing-relay\Settings`;
5. writes `relayUrl` into the copied config JSON when `-RelayUrl` is given and
   checks that the JSON still parses; the stored provider order is kept (Groq
   first, Gemini as backup) unless `-GeminiFirst` moves `gemini` to the front
   of `sttOrder` and `llmOrder` in the **fork's** config only — the store
   mod's config keeps its original order;
6. runs `windhawk-cli mod disable ai-voice-typing` and sets `Disabled=1` on the
   store mod (its storage stays untouched);
7. restarts Windhawk (`windhawk.exe -restart -tray-only`) and logs whether the
   fork DLL is loaded; log: `mod\install.log`.

**Where the fork actually runs.** AI Voice Typing is a Windhawk *tool mod*: it
does not stay inside `windhawk.exe`, Windhawk launches a dedicated host process
for it — `windhawk-mod.exe` or `windhawk-mod-elevated.exe` with
`-windhawk-tool-mod "local@ai-voice-typing-relay" -tool-mod
"local@ai-voice-typing-relay"` on the command line — and the fork DLL is loaded
there (this is the process that owns the tray icon, the overlay and the hotkeys).
So "loaded" means the DLL shows up in that host process, not in `windhawk.exe`.
If a host is already alive when Windhawk restarts, the new host waits up to 3 s
for it (legacy tool-mod instance mutex) and otherwise exits; if the installer
reports `CHECK NEEDED … forkLoaded=False`, wait a few seconds, make sure no old
`windhawk-mod*.exe … -tool-mod "local@ai-voice-typing-relay"` process is still
running (`Get-CimInstance Win32_Process -Filter "Name like 'windhawk%'"`), and
restart Windhawk again.

Then turn the VPN off and dictate: the tray/settings entry is now **AI Voice
Typing (relay)**. The Providers page shows **Relay URL (optional)** — leave it
empty to connect directly (identical to the store mod), or set it to the Worker
URL to route every built-in provider (Groq, Gemini, OpenRouter, Mistral, OpenAI)
through the relay. "Test text" / "Test voice" also use the relay. The saved
order (`sttOrder`, `llmOrder`) is **Groq first with Gemini as the backup**, so
from a restricted country a dictation first tries Groq (the relay answers
`403`) and then falls back to Gemini; pass `-GeminiFirst` to the installer (or
reorder in
Providers) if you want Gemini tried first.

## Rollback

```powershell
powershell -ExecutionPolicy Bypass -File .\mod\Uninstall-VoiceRelayMod.ps1
```

Removes `local@ai-voice-typing-relay` (and its copied storage), sets
`Disabled=0` on `ai-voice-typing`, restarts Windhawk. The store mod's config and
keys were never modified. Alternatively just re-enable "AI Voice Typing" in
Windhawk (both mods must not be enabled at once: they register the same
hotkeys).

## What the mod patch changes (upstream v1.0.0 → fork)

* header: `@id ai-voice-typing-relay`, `@name AI Voice Typing (relay)`, short
  fork note in the readme block; everything else in the mod is upstream code;
* `Config::relayUrl` — saved/loaded in the config JSON, cleaned by
  `NormalizeConfig` (trimmed/capped to 300 chars);
* **Providers → Relay URL (optional)** edit field (`relay-url`); live-saved via
  the existing `IsTypedField` / `SaveFields` mechanism;
* `ProviderBase()` — when `relayUrl` is a valid `https://…` URL without
  whitespace, `?` or `#`, a built-in provider's base `https://host/path` becomes
  `<relay>/host/path` (the relay URL may contain a path, which is where the
  Worker's secret token segment goes); an empty or malformed relay URL keeps the
  direct connection exactly as before. The `custom` (OpenAI-compatible) provider
  is not relayed and still text-only;
* `ListGroqModels()` uses `ProviderBase("groq", "")` instead of the removed
  `kGroqApi` constant. Chat, transcription (Groq/OpenAI/Mistral multipart,
  Gemini audio-in-chat), OpenRouter attribution headers and the key tests all
  already went through `ProviderBase`.
* `SettingsWindow::Open` creates the settings window with `WS_CLIPCHILDREN`.
  Without it the Direct2D `ID2D1HwndRenderTarget` (which presents over the
  whole client area) painted on top of the native child `Edit` controls, so the
  text fields (API keys, model names, Relay URL) looked empty — no text, no
  placeholder, no caret — even though they took input. The same call and bug
  exist upstream v1.0.0; the fork carries the one-line fix.

## Worker behaviour

* `RELAY_TOKEN` is required (unset/empty ⇒ `503`, nothing forwarded).
  `GET|POST|HEAD /<token>/<upstream-host>/<path>?<query>` → forwards to
  `https://<upstream-host>/<path>?<query>`; wrong/missing token ⇒ `404`; other
  methods ⇒ `405`; unknown upstream host ⇒ `400`; upstream fetch failure ⇒
  `502` (generic message).
* Allowed upstreams: `api.groq.com`, `generativelanguage.googleapis.com`,
  `openrouter.ai`, `api.mistral.ai`, `api.openai.com`.
* Forwarded request headers: `authorization`, `content-type`, `accept`,
  `http-referer`, `x-title`, `x-goog-api-key` (nothing else leaves the edge).
* Response: status, body and all headers except `content-encoding`,
  `content-length`, `transfer-encoding`, `connection`, `keep-alive`,
  `set-cookie` (`x-ratelimit-*`, `retry-after` are preserved);
  `redirect: "manual"`, `accept-encoding: identity`.
* No logging of headers or bodies; no keys stored.

## Good to know

* **Settings window text fields (fixed in the fork source).** The fork's
  settings window draws its whole page with a Direct2D `ID2D1HwndRenderTarget`
  presented over the client area, and hosts the text fields as native child
  `Edit` controls. Upstream v1.0.0 creates that window with plain
  `WS_OVERLAPPEDWINDOW`, so the Direct2D surface painted over the fields and
  their text/placeholder/caret stayed invisible (typing and saving still
  worked, the Providers page looked like empty boxes). The fork adds
  `WS_CLIPCHILDREN` to the `CreateWindowEx` in `SettingsWindow::Open`
  (`WS_OVERLAPPEDWINDOW | WS_CLIPCHILDREN`), one line, no other changes.
* **Why not Groq from a restricted country?** Cloudflare attaches the original
  visitor's country to a Worker's fetch() when the destination is itself on
  Cloudflare (Groq, OpenAI, a trace to `www.cloudflare.com` shows the country
  code in `loc=` even from the Worker). Setting `CF-IPCountry` /
  `CF-Connecting-IP` on the outgoing request is ignored, a Durable Object
  subrequest behaves the same, and raw TCP sockets cannot connect to
  Cloudflare-fronted hosts (`proxy request failed … HTTP-based service`).
  Gemini (`generativelanguage.googleapis.com`, Google's own network) simply
  sees the Worker's Cloudflare egress address and works from there.
  If Groq is ever required from such a country, the same request format can be
  sent to a non-Cloudflare relay instead (for example a Deno Deploy or Vercel
  function, or a Google Apps Script web app) — point `relayUrl` at it; the
  Worker code is plain Fetch API and ports almost unchanged.
* Verified on the deployed Worker: from local ISP probes in a restricted
  country Gemini is reachable through the relay (valid key: `200` on `/models`,
  chat completion `200`, and the mod's `input_audio` transcription request
  `200`), while the same key directly from that country gets `400 User location
  is not supported for the API use`; through the relay Groq answers
  `403 Forbidden` in exactly the same shape as a direct request (no change).
  Wrong token → `404`.
* Free plan: 100,000 Worker requests/day, 10 ms CPU per request — dictation
  uses a handful of requests per phrase, so this is plenty.
* If the fork's config is edited directly in the registry
  (`HKLM\SOFTWARE\Windhawk\Engine\ModsWritable\local@ai-voice-typing-relay\LocalStorage\config_<SID>`),
  restart Windhawk (`windhawk.exe -restart -tray-only`) or change a setting in
  the mod UI so the running host reloads the config; the mod only saves its
  config when a setting changes, so a direct edit survives a restart.
* To check the relay from the PC (works from a restricted country without a
  VPN), call the relay with a dummy key:
  `GET <relay-url>/generativelanguage.googleapis.com/v1beta/models?key=invalid`
  answers `400` with Google's JSON error when the token and route are right;
  a wrong token answers `404 {"error":"relay: not found"}`.
* If the deployed `*.workers.dev` host is ever blocked by the ISP (it was
  reachable from local ISPs when checked), attach a custom domain to the
  Worker in the Cloudflare dashboard and use that URL as the Relay URL — no mod
  change needed.
* The Worker's `RELAY_TOKEN` is a credential too: `deploy-info.json` and this
  README/project folder with that file must not be published. Removing
  `deploy-info.json` (or the `<token>` from the URL) before sharing is enough;
  the Worker itself holds only `RELAY_TOKEN` and no provider keys.
