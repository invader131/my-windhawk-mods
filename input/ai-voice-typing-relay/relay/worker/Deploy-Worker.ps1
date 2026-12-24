<#
    Deploy-Worker.ps1

    One-shot deploy of the relay Worker to the user's own Cloudflare account
    (Workers Free plan, no card) using Wrangler.

    1. makes sure Wrangler is installed in %TEMP%\opencode\wrangler-tool
       (npx wrangler is avoided: on this machine npm skipped Wrangler's
       optional @cloudflare/workerd-windows-64 package inside npx);
    2. runs `wrangler login` if there is no saved login (opens the browser:
       sign in to Cloudflare and click Allow);
    3. generates a random RELAY_TOKEN (unless -RelayToken is given) and runs
       `wrangler deploy --var RELAY_TOKEN:<token>`;
    4. prints the Worker URL and the full relay URL to paste into the mod's
       "Relay URL" box, and saves them to deploy-info.json here.

    Run from a normal PowerShell (no admin needed for Cloudflare).
#>
[CmdletBinding()]
param(
    [string]$RelayToken = '',
    [string]$WorkerName = 'ai-voice-typing-relay'
)

# Keep Continue: Windows PowerShell 5.1 turns native stderr output (wrangler's
# "Proxy environment variables detected" warning) into a terminating error
# under 'Stop'. Exit codes are checked explicitly below instead.
$ErrorActionPreference = 'Continue'
$Here      = $PSScriptRoot
$ToolDir   = Join-Path $env:TEMP 'opencode\wrangler-tool'
$Wrangler  = Join-Path $ToolDir 'node_modules\.bin\wrangler.cmd'
$InfoFile  = Join-Path (Split-Path -Parent $Here) 'deploy-info.json'
$env:WRANGLER_SEND_METRICS = 'false'
$env:WRANGLER_HIDE_BANNER  = 'true'

function Step([string]$m) { Write-Host "== $m" }

if (-not (Test-Path -LiteralPath $Wrangler)) {
    Step "installing wrangler into $ToolDir"
    New-Item -ItemType Directory -Force -Path $ToolDir | Out-Null
    if (-not (Test-Path -LiteralPath (Join-Path $ToolDir 'package.json'))) {
        '{"name":"wrangler-tool","private":true}' | Set-Content -LiteralPath (Join-Path $ToolDir 'package.json') -Encoding ASCII
    }
    Push-Location $ToolDir
    try {
        & npm install wrangler@4 --no-audit --no-fund --loglevel=error
        if ($LASTEXITCODE -ne 0) { throw 'npm install wrangler failed' }
        # npx can miss this optional dependency; install it explicitly once.
        & npm install '@cloudflare/workerd-windows-64' --no-audit --no-fund --loglevel=error
        if ($LASTEXITCODE -ne 0) { throw 'npm install @cloudflare/workerd-windows-64 failed' }
    } finally { Pop-Location }
}

Push-Location $Here
try {
    $who = & $Wrangler whoami 2>&1 | Out-String
    $whoCode = $LASTEXITCODE
    if ($whoCode -ne 0 -or $who -notmatch 'You are logged in') {
        Step 'not logged in to Cloudflare: launching "wrangler login" (approve in the browser)'
        & $Wrangler login 2>&1 | ForEach-Object { Write-Host $_ }
        if ($LASTEXITCODE -ne 0) { throw 'wrangler login did not finish' }
    }

    if (-not $RelayToken) {
        $bytes = New-Object byte[] 24
        [System.Security.Cryptography.RandomNumberGenerator]::Create().GetBytes($bytes)
        $RelayToken = ([BitConverter]::ToString($bytes) -replace '-', '').ToLower()
    }
    if ($RelayToken -notmatch '^[A-Za-z0-9_-]{16,}$') { throw 'RelayToken must be at least 16 chars of [A-Za-z0-9_-]' }

    Step "deploying $WorkerName"
    $deployOut = & $Wrangler deploy --var "RELAY_TOKEN:$RelayToken" 2>&1 | Out-String
    Write-Host $deployOut
    if ($LASTEXITCODE -ne 0) { throw 'wrangler deploy failed' }

    $m = [regex]::Match($deployOut, 'https://[A-Za-z0-9.-]+\.workers\.dev')
    if (-not $m.Success) { throw 'could not find the deployed https://...workers.dev URL in wrangler output' }
    $workerUrl = $m.Value
    $relayUrl  = "$workerUrl/$RelayToken"

    $info = [ordered]@{ workerUrl = $workerUrl; relayToken = $RelayToken; relayUrl = $relayUrl; deployedAt = (Get-Date).ToString('s') }
    ($info | ConvertTo-Json) | Set-Content -LiteralPath $InfoFile -Encoding UTF8
    Write-Host ''
    Write-Host "Worker URL : $workerUrl"
    Write-Host "Relay URL  : $relayUrl   <- paste into Providers -> Relay URL"
    Write-Host "Saved      : $InfoFile"
} finally { Pop-Location }
