<#
.SYNOPSIS
    Copies every locally created/modified Windhawk mod source into this repo.

.DESCRIPTION
    Windhawk keeps the authoritative source of each installed mod in
    %ProgramData%\Windhawk\ModsSource. Mods whose file name starts with "local@"
    are the ones created or edited on this machine (as opposed to mods installed
    straight from the Windhawk catalog, which this repo does not track).

    Each mod lives in <category>\<mod-id>\local@<mod-id>.wh.cpp. The script finds a
    mod's existing file wherever it sits, so moving it between categories is fine,
    and only writes when the content actually differs (CRLF/LF differences are
    ignored). A mod that is not in the repo yet is written to mods\ and reported as
    uncategorised; a repo mod that is no longer installed is reported so it can be
    moved to archive\.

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

# Compare text with CRLF/LF unified so a checkout with different line endings is not
# reported (and rewritten) as a change on every run.
function Read-Normalized([string]$Path) {
    (([System.IO.File]::ReadAllText($Path)) -replace "`r`n", "`n")
}
function Get-ModId([string]$FileName) {
    $FileName -replace '^local@', '' -replace '\.wh\.cpp$', ''
}

$skippedRoots = @('archive', 'tools', '.git')

# Existing copies in the repo, keyed by mod id: <id> -> list of full paths.
$existing = @{}
foreach ($f in Get-ChildItem $Repo -Recurse -Filter 'local@*.wh.cpp' -File) {
    $rel = $f.FullName.Substring($Repo.Length).TrimStart('\')
    if ($skippedRoots -contains ($rel -split '\\')[0]) { continue }
    $id = Get-ModId $f.Name
    if (-not $existing.ContainsKey($id)) { $existing[$id] = @() }
    $existing[$id] += $f.FullName
}

$added = @()
$updated = @()
$uncategorised = @()
$duplicates = @()
$installed = @{}

foreach ($file in Get-ChildItem $Source -Filter 'local@*.wh.cpp' -File) {
    $id = Get-ModId $file.Name
    $installed[$id] = $true

    $copies = @($existing[$id] | Where-Object { $_ })
    $dest = if ($copies.Count) { $copies[0] } else { Join-Path (Join-Path $Repo 'mods') $file.Name }
    if ($copies.Count -gt 1) { $duplicates += "$id ($($copies.Count) copies)" }
    if (-not $copies.Count) { $uncategorised += $id }

    $exists = Test-Path $dest
    if ($exists -and ((Read-Normalized $dest) -ceq (Read-Normalized $file.FullName))) { continue }

    if (-not $DryRun) {
        $dir = Split-Path -Parent $dest
        if (-not (Test-Path $dir)) { New-Item -ItemType Directory -Path $dir | Out-Null }
        Copy-Item $file.FullName $dest -Force
    }
    if ($exists) { $updated += $id } else { $added += $id }
}

$orphans = $existing.Keys | Where-Object { -not $installed.ContainsKey($_) } | Sort-Object
$stray = Get-ChildItem $Repo -Recurse -Filter '*.wh.cpp' -File |
    Where-Object {
        $rel = $_.FullName.Substring($Repo.Length).TrimStart('\')
        ($skippedRoots -notcontains ($rel -split '\\')[0]) -and ($_.Name -notlike 'local@*')
    } |
    ForEach-Object { $_.FullName.Substring($Repo.Length).TrimStart('\') }

if ($DryRun) { 'dry run (nothing written)' }
'added          : ' + $(if ($added) { $added -join ', ' } else { '(none)' })
'updated        : ' + $(if ($updated) { $updated -join ', ' } else { '(none)' })
"installed mods : $($installed.Count)  /  tracked in repo: $($existing.Count)"
if ($uncategorised) { 'uncategorised  : ' + ($uncategorised -join ', ') + ' (written to mods\, move into a category)' }
if ($orphans) { 'not installed  : ' + ($orphans -join ', ') + ' (move to archive\ or delete)' }
if ($duplicates) { 'duplicates     : ' + ($duplicates -join ', ') }
if ($stray) { 'non-local@ .wh.cpp in repo: ' + ($stray -join ', ') }
