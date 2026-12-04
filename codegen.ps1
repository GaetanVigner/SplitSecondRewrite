# Generates the recompiled C++ of the three code modules with the ReXGlue codegen: generated\default (DEFAULT.XEX, the
# loader), generated\skipper (SKIPPER.DLL) and generated\splitsecond1 (SPLITSECOND1.DLL, the game).
# game\ is your own copy of the disc (a folder or a junction to it); nothing of the game is in this repository.
# The SDK must carry Any360's xex module memory patch (Crackdown repository patches/rexglue-sdk 0132-xex-module-memory; the game also needs 0133-gpu-ring-reinit): the codegen loads
# the three images at once, SKIPPER.DLL at 0x98000000 and SPLITSECOND1.DLL at 0x88000000.
param([string]$Sdk = 'F:\Split-Second\rexglue-sdk-win-amd64')
$ErrorActionPreference = 'Stop'
$root = $PSScriptRoot
if (-not (Test-Path (Join-Path $root 'game\default.xex'))) {
    throw 'Missing game\default.xex: extract the disc into game\ (or make game\ a junction to it).'
}
Push-Location $root
try {
    & (Join-Path $Sdk 'bin\rexglue.exe') codegen splitsecond_manifest.toml
    if ($LASTEXITCODE) { throw "Codegen failed ($LASTEXITCODE)" }
} finally {
    Pop-Location
}
