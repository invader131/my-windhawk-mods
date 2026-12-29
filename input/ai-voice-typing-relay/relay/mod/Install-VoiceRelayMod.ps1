#Requires -RunAsAdministrator
<#
    Install-VoiceRelayMod.ps1

    Installs the local Windhawk fork "AI Voice Typing (relay)"
    (id: local@ai-voice-typing-relay) from ai-voice-typing.wh.cpp next to this
    script.

    Steps (elevated PowerShell required):
      1. back up an existing fork source + registry key
      2. windhawk-cli mod install --file ai-voice-typing.wh.cpp --yes
      3. windhawk-cli mod compile local@ai-voice-typing-relay
      4. copy the current config and DPAPI-encrypted provider keys from the
         store mod (ai-voice-typing) into the fork's LocalStorage; the config
         (config_<SID>) always replaces whatever the fork has (a local mod can
         auto-load and write a default config before this step), unless
         -KeepForkConfig is passed; keys already present in the fork are kept
      5. with -RelayUrl, write that URL as relayUrl in the copied config; the
         stored provider order is kept (Groq first, Gemini the backup the mod
         falls back to), unless -GeminiFirst moves "gemini" to the front of
         sttOrder and llmOrder: from a restricted country Groq and OpenAI stay
         blocked through the Cloudflare Worker (it forwards the visitor's
         country to Cloudflare-fronted upstreams), so -GeminiFirst avoids the
         failed Groq attempt; Gemini works through the relay
      6. disable the store mod ai-voice-typing (its storage stays untouched,
         so rollback is just re-enabling it)
      7. restart Windhawk (tray-only) and report whether the fork DLL loaded
         in its Windhawk tool-mod host (windhawk-mod.exe or
         windhawk-mod-elevated.exe -windhawk-tool-mod "local@ai-voice-typing-relay")

    Everything is appended to install.log next to this script.
#>
[CmdletBinding()]
param(
    [string]$RelayUrl = '',
    [switch]$KeepStoreMod,
    [switch]$GeminiFirst,
    [switch]$KeepForkConfig,
    [switch]$NoRestart
)

# Keep Continue: Windows PowerShell 5.1 turns native stderr output (Windhawk
# CLI progress messages) into a terminating error under 'Stop'. Exit codes and
# post-conditions are checked explicitly below instead.
$ErrorActionPreference = 'Continue'
$ModId        = 'local@ai-voice-typing-relay'
$StoreId      = 'ai-voice-typing'
$Cli          = 'C:\Program Files\Windhawk\windhawk-cli.exe'
$WindhawkExe  = 'C:\Program Files\Windhawk\windhawk.exe'
$ModsSrc      = 'C:\ProgramData\Windhawk\ModsSource'
$EngineMods   = 'C:\ProgramData\Windhawk\Engine\Mods'
$ModsKey      = "HKLM:\SOFTWARE\Windhawk\Engine\Mods\$ModId"
$StoreKey     = "HKLM:\SOFTWARE\Windhawk\Engine\Mods\$StoreId"
$WritableRoot = 'HKLM:\SOFTWARE\Windhawk\Engine\ModsWritable'
$StoreStorage = Join-Path $WritableRoot "$StoreId\LocalStorage"
$ForkStorage  = Join-Path $WritableRoot "$ModId\LocalStorage"
$Source       = Join-Path $PSScriptRoot 'ai-voice-typing.wh.cpp'
$Log          = Join-Path $PSScriptRoot 'install.log'
$Stamp        = Get-Date -Format 'yyyyMMdd-HHmmss'
$BackupDir    = Join-Path $PSScriptRoot "backup-$Stamp"

function Log([string]$m) {
    $line = "[$(Get-Date -Format 'HH:mm:ss')] $m"
    Write-Host $line
    Add-Content -LiteralPath $Log -Value $line -Encoding UTF8
}

Remove-Item -LiteralPath $Log -ErrorAction SilentlyContinue
Log "=== AI Voice Typing relay fork install $Stamp ==="
Log "source    : $Source (exists: $(Test-Path -LiteralPath $Source))"
if (-not (Test-Path -LiteralPath $Source)) { Log 'FATAL: source not found'; exit 2 }
if (-not (Test-Path -LiteralPath $Cli)) { Log "FATAL: windhawk-cli not found at $Cli"; exit 2 }

$head = (Get-Content -LiteralPath $Source -TotalCount 4) -join ' | '
Log "source head: $head"
if ($head -notmatch '@id\s+ai-voice-typing-relay') {
    Log 'FATAL: source is not the relay fork (@id ai-voice-typing-relay)'
    exit 2
}

if ($RelayUrl) {
    $RelayUrl = $RelayUrl.Trim()
    while ($RelayUrl.EndsWith('/')) { $RelayUrl = $RelayUrl.Substring(0, $RelayUrl.Length - 1) }
    if ($RelayUrl -notmatch '^https://[^\s"\\?#]+$') {
        Log "FATAL: -RelayUrl must be an https:// URL without spaces, quotes, backslashes, query or fragment"
        exit 2
    }
    $segments = @(([Uri]$RelayUrl).AbsolutePath.Trim('/') -split '/' | Where-Object { $_ })
    if ($segments.Count -ne 1) {
        Log "FATAL: -RelayUrl must be <worker-url>/<token> (exactly one path segment, the relay token); got $($segments.Count) segments"
        exit 2
    }
    $masked = $RelayUrl -replace '^(https://[^/]+)/.+$', '$1/<path-hidden>'
    Log "relay URL : $masked"
} else {
    Log 'relay URL : (not passed; set it later in the mod UI Providers -> Relay URL, or re-run with -RelayUrl)'
}

# ---- 1. backup the fork (if it was installed before) ------------------------
New-Item -ItemType Directory -Force -Path $BackupDir | Out-Null
$installedSrc = Join-Path $ModsSrc "$ModId.wh.cpp"
if (Test-Path -LiteralPath $installedSrc) {
    Copy-Item -LiteralPath $installedSrc -Destination (Join-Path $BackupDir "$ModId.wh.cpp") -Force
    Log 'backed up the existing fork source'
}
if (Test-Path -LiteralPath $ModsKey) {
    & reg.exe export "HKLM\SOFTWARE\Windhawk\Engine\Mods\$ModId" (Join-Path $BackupDir 'fork-mod-registry.reg') /y *> $null
    Log "backup: exported fork registry key (exit=$LASTEXITCODE)"
}
$storeBefore = Get-ItemProperty -LiteralPath $StoreKey -ErrorAction SilentlyContinue
Log "store mod present: $([bool]$storeBefore), Disabled before: $($storeBefore.Disabled)"

# ---- 2. install the fork source + compile -----------------------------------
$install = & $Cli mod install --file $Source --yes 2>&1
$installCode = $LASTEXITCODE
Log "mod install --file exit=$installCode"
$install | ForEach-Object { Log "  $_" }
if (-not (Test-Path -LiteralPath $installedSrc)) {
    Log 'install did not place the source into ModsSource -> copying it manually'
    Copy-Item -LiteralPath $Source -Destination $installedSrc -Force
}
$headAfter = (Get-Content -LiteralPath $installedSrc -TotalCount 4) -join ' | '
Log "installed source head: $headAfter"
if ($headAfter -notmatch 'ai-voice-typing-relay') { Log 'FATAL: installed source is not the fork'; exit 3 }

$compile = & $Cli mod compile $ModId 2>&1
$compileCode = $LASTEXITCODE
Log "mod compile $ModId exit=$compileCode"
$compile | ForEach-Object { Log "  $_" }
if ($compileCode -ne 0) { Log 'FATAL: compile failed, store mod left untouched'; exit 4 }

$props = Get-ItemProperty -LiteralPath $ModsKey -ErrorAction SilentlyContinue
if (-not (Test-Path -LiteralPath $ModsKey)) {
    Log 'FATAL: fork registry key missing after install'; exit 4
}
Log ("fork state: Disabled={0} Version={1} Library={2}" -f $props.Disabled, $props.Version, $props.LibraryFileName)
$dlls = @(Get-ChildItem -Path $EngineMods -Recurse -Filter "$ModId*.dll" -ErrorAction SilentlyContinue | Sort-Object LastWriteTime -Descending)
$dlls | ForEach-Object { Log ("dll: {0}  {1} bytes  {2}" -f $_.FullName, $_.Length, $_.LastWriteTime) }
if (-not $dlls) { Log 'FATAL: no fork DLL found after compile'; exit 4 }
# A fresh local mod has no Disabled value at all (which means enabled).
if ($props.Disabled -ne 0) {
    Set-ItemProperty -LiteralPath $ModsKey -Name Disabled -Value 0 -Type DWord
    Log 'fork Disabled was unset/non-zero -> set Disabled=0'
}

# ---- 3. copy config + encrypted provider keys from the store mod ------------
if (-not (Test-Path -LiteralPath $ForkStorage)) {
    New-Item -Path $ForkStorage -Force | Out-Null
    Log "created $ForkStorage"
}
if (Test-Path -LiteralPath $StoreStorage) {
    $srcKey = Get-Item -LiteralPath $StoreStorage
    $existing = @((Get-Item -LiteralPath $ForkStorage).GetValueNames())
    $copied = 0
    foreach ($name in $srcKey.GetValueNames()) {
        $hadIt = $existing -contains $name
        # The user's config is the source of truth: overwrite a fork config
        # (Windhawk can auto-load a fresh local mod and write its defaults).
        if ($hadIt -and -not (($name -like 'config_*') -and -not $KeepForkConfig)) { continue }
        $kind = $srcKey.GetValueKind($name)
        $val = $srcKey.GetValue($name, $null, [Microsoft.Win32.RegistryValueOptions]::DoNotExpandEnvironmentNames)
        if ($kind -eq [Microsoft.Win32.RegistryValueKind]::Binary) {
            New-ItemProperty -LiteralPath $ForkStorage -Name $name -PropertyType Binary -Value ([byte[]]$val) -Force | Out-Null
        } elseif ($kind -eq [Microsoft.Win32.RegistryValueKind]::String) {
            New-ItemProperty -LiteralPath $ForkStorage -Name $name -PropertyType String -Value ([string]$val) -Force | Out-Null
        } else {
            New-ItemProperty -LiteralPath $ForkStorage -Name $name -PropertyType $kind -Value $val -Force | Out-Null
        }
        $copied++
        $shown = if ($name -like 'config_*') { $name } else { ($name -replace '^(groqKey)_S-.*$', '$1_<sid>') -replace '^(key_[a-z]+)_S-.*$', '$1_<sid>' }
        $what = if ($hadIt) { 'replaced from store' } else { 'copied' }
        Log "storage $what`: $shown ($kind)"
    }
    if ($copied -eq 0) { Log 'storage: fork already had these values, nothing copied' }
} else {
    Log "WARNING: store storage not found at $StoreStorage (no config/keys to copy)"
}

# ---- 3b. copy the store mod's Settings (e.g. showTrayIcon) ------------------
$storeSettings = "HKLM:\SOFTWARE\Windhawk\Engine\Mods\$StoreId\Settings"
$forkSettings  = "HKLM:\SOFTWARE\Windhawk\Engine\Mods\$ModId\Settings"
if (Test-Path -LiteralPath $storeSettings) {
    if (-not (Test-Path -LiteralPath $forkSettings)) { New-Item -Path $forkSettings -Force | Out-Null }
    $sKey = Get-Item -LiteralPath $storeSettings
    $existingS = @((Get-Item -LiteralPath $forkSettings).GetValueNames())
    foreach ($name in $sKey.GetValueNames()) {
        if ($existingS -contains $name) { continue }
        $kind = $sKey.GetValueKind($name)
        $val = $sKey.GetValue($name)
        $ptype = switch ("$kind") {
            'String' { 'String' }
            'ExpandString' { 'ExpandString' }
            'DWord' { 'DWord' }
            'QWord' { 'QWord' }
            'MultiString' { 'MultiString' }
            'Binary' { 'Binary' }
            default { $null }
        }
        if ($ptype) {
            New-ItemProperty -LiteralPath $forkSettings -Name $name -PropertyType $ptype -Value $val -Force | Out-Null
            Log "setting copied: $name = $val"
        } else {
            Log "setting skipped (unsupported kind $kind): $name"
        }
    }
} else {
    Log "store mod has no Settings subkey (nothing to copy; tray icon uses the mod default)"
}

# ---- 4. write -RelayUrl into the fork's config JSON -------------------------
if ($RelayUrl) {
    $sid = [System.Security.Principal.WindowsIdentity]::GetCurrent().User.Value
    $cfgName = "config_$sid"
    $dstKey = Get-Item -LiteralPath $ForkStorage
    $names = @($dstKey.GetValueNames())
    if ($names -notcontains $cfgName) {
        $cfgs = @($names | Where-Object { $_ -like 'config_*' })
        if ($cfgs.Count -eq 1) { $cfgName = $cfgs[0] } else { $cfgName = '' }
    }
    if ($cfgName -and ($names -contains $cfgName)) {
        $json = [string]$dstKey.GetValue($cfgName, $null, [Microsoft.Win32.RegistryValueOptions]::DoNotExpandEnvironmentNames)
        $escaped = $RelayUrl.Replace('\', '\\').Replace('"', '\"')
        $field = [regex]::Match($json, '"relayUrl"\s*:\s*"(?:[^"\\]|\\.)*"')
        if ($field.Success) {
            $newJson = $json.Substring(0, $field.Index) + '"relayUrl":"' + $escaped + '"' +
                       $json.Substring($field.Index + $field.Length)
        } else {
            $anchor = [regex]::Match($json, '"sttModel"\s*:\s*"(?:[^"\\]|\\.)*"')
            if (-not $anchor.Success) { Log 'WARNING: config JSON has no sttModel anchor; set the Relay URL in the mod UI'; $newJson = '' }
            else {
                $newJson = $json.Substring(0, $anchor.Index + $anchor.Length) + ',"relayUrl":"' + $escaped + '"' +
                           $json.Substring($anchor.Index + $anchor.Length)
            }
        }
        if ($newJson) {
            Set-ItemProperty -LiteralPath $ForkStorage -Name $cfgName -Value $newJson
            $check = [string](Get-Item -LiteralPath $ForkStorage).GetValue($cfgName)
            if ($check -like "*`"relayUrl`":`"$escaped`"*") { Log "relayUrl written into $cfgName" }
            else { Log 'WARNING: relayUrl verification failed' }
            $parsed = $true
            try { $null = $newJson | ConvertFrom-Json } catch { $parsed = $false }
            Log "config JSON parses after relayUrl: $parsed"

            # ---- 4b. optionally move Gemini first in the order lists --------
            if ($GeminiFirst) {
                $ordered = $newJson
                foreach ($fieldName in 'sttOrder', 'llmOrder') {
                    $m = [regex]::Match($ordered, '"' + $fieldName + '"\s*:\s*\[([^\]]*)\]')
                    if (-not $m.Success) { Log "WARNING: config has no $fieldName array; left unchanged"; continue }
                    $items = @([regex]::Matches($m.Groups[1].Value, '"((?:[^"\\]|\\.)*)"') | ForEach-Object { $_.Groups[1].Value })
                    if ($items -notcontains 'gemini') { Log "WARNING: $fieldName has no gemini entry; left unchanged"; continue }
                    if ($items[0] -eq 'gemini') { Log "$fieldName already starts with gemini"; continue }
                    $rest = @($items | Where-Object { $_ -ne 'gemini' })
                    $newList = (@('gemini') + $rest | ForEach-Object { '"' + $_ + '"' }) -join ','
                    $replacement = '"' + $fieldName + '":[' + $newList + ']'
                    $ordered = $ordered.Substring(0, $m.Index) + $replacement + $ordered.Substring($m.Index + $m.Length)
                    Log "$fieldName reordered: $(@('gemini') + $rest) (was: $($items -join ', '))"
                }
                if ($ordered -ne $newJson) {
                    $orderedOk = $true
                    try { $null = $ordered | ConvertFrom-Json } catch { $orderedOk = $false }
                    if ($orderedOk) {
                        Set-ItemProperty -LiteralPath $ForkStorage -Name $cfgName -Value $ordered
                        Log "provider order updated in $cfgName (gemini first; keys for the other providers are still stored)"
                    } else {
                        Log 'WARNING: reordered config JSON failed to parse -> provider order left as copied'
                    }
                }
            } else {
                Log 'provider order kept as stored (Groq first, Gemini backup); pass -GeminiFirst to move gemini to the front'
            }
        }
    } else {
        Log 'WARNING: no config value in the fork storage yet; set the Relay URL in the mod UI'
    }
}

# ---- 5. disable the store mod (storage kept for rollback) -------------------
if (-not $KeepStoreMod -and (Test-Path -LiteralPath $StoreKey)) {
    $dis = & $Cli mod disable $StoreId 2>&1
    Log "mod disable $StoreId exit=$LASTEXITCODE"
    $dis | ForEach-Object { Log "  $_" }
    Set-ItemProperty -LiteralPath $StoreKey -Name Disabled -Value 1 -Type DWord
    $after = Get-ItemProperty -LiteralPath $StoreKey
    if ($after.Disabled -ne 1) { Log 'WARNING: store mod Disabled is not 1 after disable' }
    Log "store mod '$StoreId' disabled: Disabled=$($after.Disabled) (its storage/keys are untouched)"
}

# ---- 6. restart Windhawk so the fork loads ----------------------------------
$loaded = $false
if (-not $NoRestart -and (Test-Path -LiteralPath $WindhawkExe)) {
    Log 'restarting Windhawk (tray-only)...'
    & $WindhawkExe -restart -tray-only 2>&1 | Out-Null
    Start-Sleep -Seconds 12
    foreach ($p in @(Get-Process -Name 'windhawk', 'windhawk-mod', 'windhawk-mod-elevated' -ErrorAction SilentlyContinue)) {
        $mods = @($p.Modules | Where-Object { $_.ModuleName -like '*ai-voice-typing-relay*' })
        if ($mods) {
            $loaded = $true
            Log "loaded in $($p.ProcessName) pid=$($p.Id): $(($mods | ForEach-Object { $_.FileName }) -join ', ')"
        }
    }
    $storeLoaded = @()
    foreach ($p in @(Get-Process -Name 'windhawk', 'windhawk-mod', 'windhawk-mod-elevated' -ErrorAction SilentlyContinue)) {
        $mods = @($p.Modules | Where-Object { $_.ModuleName -like 'ai-voice-typing_*' })
        if ($mods) { $storeLoaded += "$($p.ProcessName) pid=$($p.Id)" }
    }
    Log ("store mod still loaded in: " + $(if ($storeLoaded.Count) { $storeLoaded -join '; ' } else { '(nothing)' }))
    if (-not $loaded) {
        # A tool mod runs in a host Windhawk launches, not inside windhawk.exe.
        try {
            $hosts = @(Get-CimInstance Win32_Process -Filter "Name like 'windhawk%'" -ErrorAction SilentlyContinue |
                Where-Object { $_.CommandLine -match 'ai-voice-typing-relay' })
            if ($hosts.Count) {
                $hosts | ForEach-Object { Log "host process: $($_.Name) pid=$($_.ProcessId) cmd=$($_.CommandLine)" }
            } else {
                Log 'no windhawk host process with ai-voice-typing-relay on its command line'
            }
        } catch { Log "host process check failed: $($_.Exception.Message)" }
    }
}

$ok = ($compileCode -eq 0) -and ($dlls.Count -gt 0) -and $loaded
Log ("RESULT: " + $(if ($ok) { 'OK' } else { 'CHECK NEEDED' }) + " (compile=$compileCode, dlls=$($dlls.Count), forkLoaded=$loaded)")
Log '=== done ==='
if ($ok) { exit 0 } else { exit 1 }
