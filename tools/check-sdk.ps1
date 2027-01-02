# Stops unless -Sdk's bin\rexglue.exe was built with Any360's codegen patch series (sdk\rexglue-sdk\patches in Any360):
# the public one rounds the fused vector multiply-adds twice (and mistranslates some vector packs) without a word.
# Called by codegen.ps1 and build.ps1 (the build runs the SDK's codegen too).
param([Parameter(Mandatory)][string]$Sdk)
$ErrorActionPreference = 'Stop'
$exe = Join-Path $Sdk 'bin\rexglue.exe'
$stamp = Join-Path $Sdk 'any360-rexglue.txt'
$how = "Make one with Any360's sdk\build-rexglue.ps1 -Base <the SDK install with this port's runtime> -Shared <folder> " +
    'and pass -Sdk <folder>\win-amd64 (README, "Building it yourself").'
if (-not (Test-Path -LiteralPath $exe -PathType Leaf)) { throw "No ReXGlue SDK at ${Sdk}: $exe is missing. $how" }
if (-not (Test-Path -LiteralPath $stamp -PathType Leaf)) {
    throw "Unpatched ReXGlue generator: $Sdk has no any360-rexglue.txt. $how"
}
$lines = @(Get-Content -LiteralPath $stamp)
if (-not ($lines -match '^patch \d+-fused-vector-multiply-add\.patch=')) {
    throw "ReXGlue generator without the fused vector multiply-add patch ($stamp). $how"
}
if ($lines -notcontains "rexglue.exe=$((Get-FileHash -LiteralPath $exe -Algorithm SHA256).Hash)") {
    throw "$exe is not the generator $stamp records. $how"
}
