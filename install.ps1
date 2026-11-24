# Copies the built Kosmische plugins to the standard Windows plugin folders.
# Run from an administrator PowerShell after building (Release).
$ErrorActionPreference = 'Stop'
$art = Join-Path $PSScriptRoot 'build\Kosmische_artefacts\Release'
$vst3Dest = 'C:\Program Files\Common Files\VST3'
$clapDest = 'C:\Program Files\Common Files\CLAP'
New-Item -ItemType Directory -Force $vst3Dest, $clapDest | Out-Null
Copy-Item -Recurse -Force (Join-Path $art 'VST3\Kosmische.vst3') $vst3Dest
Copy-Item -Force (Join-Path $art 'CLAP\Kosmische.clap') $clapDest
Write-Host "Installed Kosmische.vst3 and Kosmische.clap"
