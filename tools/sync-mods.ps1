<#
.SYNOPSIS
    Copies every locally created/modified Windhawk mod source into this repo.

.DESCRIPTION
    Windhawk keeps the authoritative source of each installed mod in
    %ProgramData%\Windhawk\ModsSource. Mods whose file name starts with "local@"
    are the ones created or edited on this machine (as opposed to mods installed
    straight from the Windhawk catalog, which this repo does not track).

    For each local@<id>.wh.cpp the script writes <repo>\<id>\local@<id>.wh.cpp and
    leaves semantically identical files alone (line endings are ignored when
    comparing, so a CRLF/LF difference does not count as a change). It then reports
    repo folders that no longer have a matching installed source, and stray source
    files inside a mod folder, so the README can be updated by hand.

    The script only ever copies files into this repository. It never deletes
    anything and never touches C:\ProgramData\Windhawk.

.PARAMETER DryRun
    Report what would change without writing any file.

.EXAMPLE
    powershell -ExecutionPolicy Bypass -File tools\sync-mods.ps1

.EXAMPLE
    powershell -ExecutionPolicy Bypass -File tools\sync-mods.ps1 -DryRun
#>
[CmdletBinding()]
param(
    [string]$Source = 'C:\ProgramData\Windhawk\ModsSource',
    [string]$Repo = '',
    [switch]$DryRun
)

$ErrorActionPreference = 'Stop'
if (-not $Repo) {
    $scriptDir = Split-Path -Parent $MyInvocation.MyCommand.Definition
    $Repo = Split-Path -Parent $scriptDir
}
if (-not (Test-Path $Source)) { throw "Windhawk mod source folder not found: $Source" }

$updated = @()
$added = @()
$sources = @{}
$specialFolders = @('tools', 'archive', '.git')

# Compare text with CRLF/LF unified so a checkout with different line endings is not
# reported (and rewritten) as a change on every run.
function Read-Normalized([string]$Path) {
    (([System.IO.File]::ReadAllText($Path)) -replace "`r`n", "`n")
}

foreach ($file in Get-ChildItem $Source -Filter 'local@*.wh.cpp' -File) {
    $id = $file.Name -replace '^local@', '' -replace '\.wh\.cpp$', ''
    $sources[$id] = $true
    $dir = Join-Path $Repo $id
    $dest = Join-Path $dir $file.Name
    $exists = Test-Path $dest

    if ($exists -and ((Read-Normalized $dest) -ceq (Read-Normalized $file.FullName))) { continue }

    if ($DryRun) {
        if ($exists) { $updated += $id } else { $added += $id }
        continue
    }

    if (-not (Test-Path $dir)) { New-Item -ItemType Directory -Path $dir | Out-Null }
    Copy-Item $file.FullName $dest -Force
    if ($exists) { $updated += $id } else { $added += $id }
}

$modFolders = Get-ChildItem $Repo -Directory | Where-Object { $_.Name -notin $specialFolders }

# Folders whose mod is no longer installed (candidates for archive/ or removal).
$orphans = $modFolders | Where-Object { -not $sources.ContainsKey($_.Name) } | Select-Object -ExpandProperty Name

# Sources sitting in a mod folder under an unexpected file name (e.g. left over
# after the mod was renamed).
$stale = @()
foreach ($mod in $modFolders) {
    $expected = "local@$($mod.Name).wh.cpp"
    foreach ($f in Get-ChildItem $mod.FullName -Filter '*.wh.cpp' -File) {
        if ($f.Name -ne $expected) { $stale += "$($mod.Name)\$($f.Name)" }
    }
}

if ($DryRun) { "dry run (nothing written)" }
"added   : " + $(if ($added) { $added -join ', ' } else { '(none)' })
"updated : " + $(if ($updated) { $updated -join ', ' } else { '(none)' })
"installed local@ mods: $($sources.Count)"
if ($orphans) { "no longer installed (move to archive/ or delete): " + ($orphans -join ', ') }
if ($stale) { "unexpected file names: " + ($stale -join ', ') }
