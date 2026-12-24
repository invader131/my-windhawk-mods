#Requires -RunAsAdministrator
<#
    Uninstall-VoiceRelayMod.ps1

    Removes the local Windhawk fork "AI Voice Typing (relay)"
    (local@ai-voice-typing-relay), re-enables the store mod ai-voice-typing
    and restarts Windhawk. The fork's copied LocalStorage (including the
    encrypted key copies) is deleted; the store mod's own storage was never
    changed.
#>
[CmdletBinding()]
param([switch]$NoRestart)

$ErrorActionPreference = 'Continue'
$ModId       = 'local@ai-voice-typing-relay'
$StoreId     = 'ai-voice-typing'
$Cli         = 'C:\Program Files\Windhawk\windhawk-cli.exe'
$WindhawkExe = 'C:\Program Files\Windhawk\windhawk.exe'
$Log         = Join-Path $PSScriptRoot 'uninstall.log'

function Log([string]$m) {
    $line = "[$(Get-Date -Format 'HH:mm:ss')] $m"
    Write-Host $line
    Add-Content -LiteralPath $Log -Value $line -Encoding UTF8
}

Remove-Item -LiteralPath $Log -ErrorAction SilentlyContinue
Log "=== Uninstall $ModId $(Get-Date -Format 'yyyyMMdd-HHmmss') ==="

$out = & $Cli mod uninstall $ModId 2>&1
Log "mod uninstall exit=$LASTEXITCODE"
$out | ForEach-Object { Log "  $_" }

# Fallback cleanup if the CLI did not remove the fork.
$modKey = "HKLM:\SOFTWARE\Windhawk\Engine\Mods\$ModId"
if (Test-Path -LiteralPath $modKey) {
    Log 'fork key still present after mod uninstall -> removing registry key, source and DLLs'
    Remove-Item -LiteralPath $modKey -Recurse -Force -ErrorAction SilentlyContinue
}
$srcFile = "C:\ProgramData\Windhawk\ModsSource\$ModId.wh.cpp"
if (Test-Path -LiteralPath $srcFile) {
    Remove-Item -LiteralPath $srcFile -Force
    Log "removed $srcFile"
}
Get-ChildItem 'C:\ProgramData\Windhawk\Engine\Mods' -Recurse -Filter "$ModId*.dll" -ErrorAction SilentlyContinue | ForEach-Object {
    Remove-Item -LiteralPath $_.FullName -Force
    Log "removed $($_.Name)"
}

$forkWritable = "HKLM:\SOFTWARE\Windhawk\Engine\ModsWritable\$ModId"
if (Test-Path -LiteralPath $forkWritable) {
    Remove-Item -LiteralPath $forkWritable -Recurse -Force
    Log "removed $forkWritable"
}

$storeKey = "HKLM:\SOFTWARE\Windhawk\Engine\Mods\$StoreId"
$en = & $Cli mod enable $StoreId 2>&1
Log "mod enable $StoreId exit=$LASTEXITCODE"
$en | ForEach-Object { Log "  $_" }
if (Test-Path -LiteralPath $storeKey) {
    Set-ItemProperty -LiteralPath $storeKey -Name Disabled -Value 0 -Type DWord
    $p = Get-ItemProperty -LiteralPath $storeKey
    Log "store mod '$StoreId' re-enabled: Disabled=$($p.Disabled) Library=$($p.LibraryFileName)"
} else {
    Log "WARNING: store mod key not found at $storeKey"
}

if (-not $NoRestart -and (Test-Path -LiteralPath $WindhawkExe)) {
    Log 'restarting Windhawk (tray-only)...'
    & $WindhawkExe -restart -tray-only 2>&1 | Out-Null
    Start-Sleep -Seconds 12
    $storeLoaded = $false
    foreach ($p in @(Get-Process -Name 'windhawk', 'windhawk-mod', 'windhawk-mod-elevated' -ErrorAction SilentlyContinue)) {
        $mods = @($p.Modules | Where-Object { $_.ModuleName -like 'ai-voice-typing_*' })
        if ($mods) { $storeLoaded = $true; Log "store mod loaded in $($p.ProcessName) pid=$($p.Id)" }
    }
    Log "storeLoaded=$storeLoaded"
}
Log '=== done ==='
