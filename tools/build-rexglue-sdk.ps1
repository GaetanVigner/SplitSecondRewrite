<#
.SYNOPSIS
  Builds Split/Second's ReXGlue runtime (rexruntime) and Xenos GPU plugin (rexgpu-xenos) from the pinned SDK revision
  with the patches in patches\rexglue-sdk, and installs them over a copy of the stock SDK install.

.DESCRIPTION
  The source folder is cloned from baseline.env's SDK_REPO at SDK_TAG (submodules included) when it does not exist, then
  reset to SDK_COMMIT and patched with every patch except the *.linux.patch ones, in name order. -Mirror points the
  clone and its submodules at a local ReXGlue checkout instead of the network. Windows checks out libmspack's symlinks
  as text files: they are replaced by the files they point to before the build.

  The install folder starts as a copy of -BaseInstall (an SDK install with the stock headers, CMake package and codegen
  tool); bin\rexruntime.dll, lib\rexruntime.lib and bin\rexgpu-xenos.dll are then replaced by the build's, and
  rexruntime-patch-Release.txt records the baseline, build settings and patch hashes. Its rexglue.exe stays the one of
  -BaseInstall: pass the folder to Any360's sdk\build-rexglue.ps1 -Base, and the install that makes to codegen.ps1 and
  build.ps1 -Sdk (they stop on an unpatched generator).

  The Linux SDK is built from the same patches (Linux ones included) in a jammy container by the release tooling.

.EXAMPLE
  . F:\Crackdown\tools\machine-lock.ps1
  Invoke-Unlocked -Name 'splitsecond sdk' { .\tools\build-rexglue-sdk.ps1 -Mirror F:\Split-Second\rexglue-sdk-src }
#>
param(
    [string]$WorkDir = 'F:\Split-Second\rexglue-sdk-build',
    [string]$BaseInstall = 'F:\Split-Second\rexglue-sdk-win-amd64',
    [string]$Install = 'F:\Split-Second\rexglue-sdk-win-amd64-patchset',
    [string]$Mirror  # optional local ReXGlue checkout (with its submodules) to clone from
)
$ErrorActionPreference = 'Stop'
$root = Split-Path $PSScriptRoot -Parent
$patchDir = Join-Path $root 'patches\rexglue-sdk'
$baseline = @{}
foreach ($line in Get-Content -LiteralPath (Join-Path $patchDir 'baseline.env')) {
    if ($line -match '^([A-Za-z0-9_/.\-]+)=(.*)$') { $baseline[$Matches[1]] = $Matches[2] }
}
$flags = '-march=x86-64-v2'
$targets = @('rexruntime', 'rexgpu-xenos')

function Invoke-Native([string]$What, [scriptblock]$Command) {
    # Native tools write progress to stderr; only the exit code decides.
    $ErrorActionPreference = 'Continue'
    & $Command 2>&1 | ForEach-Object { "$_" }
    if ($LASTEXITCODE) { throw "$What failed ($LASTEXITCODE)" }
}

# Toolchain: Visual Studio's clang, CMake and Ninja, with the MSVC environment.
$vswhere = Join-Path ${env:ProgramFiles(x86)} 'Microsoft Visual Studio\Installer\vswhere.exe'
$vs = "$(& $vswhere -latest -products * -requires Microsoft.VisualStudio.Component.VC.Llvm.Clang -property installationPath)".Trim()
$llvm = Join-Path $vs 'VC\Tools\Llvm\x64\bin'
$cmake = Join-Path $vs 'Common7\IDE\CommonExtensions\Microsoft\CMake\CMake\bin\cmake.exe'
$ninja = Join-Path $vs 'Common7\IDE\CommonExtensions\Microsoft\CMake\Ninja\ninja.exe'
foreach ($line in (cmd /c "`"$(Join-Path $vs 'Common7\Tools\VsDevCmd.bat')`" -arch=amd64 -host_arch=amd64 >nul && set")) {
    if ($line -match '^([^=]+)=(.*)$') { Set-Item -LiteralPath "Env:$($Matches[1])" -Value $Matches[2] }
}

# Source at the pinned commit.
if (-not (Test-Path -LiteralPath (Join-Path $WorkDir '.git'))) {
    if ($Mirror) {
        Invoke-Native 'git clone' { git clone --shared --no-checkout $Mirror $WorkDir }
        Invoke-Native 'git checkout' { git -C $WorkDir checkout -q $baseline['SDK_COMMIT'] }
        # Each submodule from the mirror's checkout of it.
        foreach ($line in (git -C $WorkDir config -f .gitmodules --get-regexp '^submodule\..*\.path$')) {
            $name, $path = $line -split ' ', 2
            $name = $name -replace '^submodule\.(.*)\.path$', '$1'
            Invoke-Native "submodule $path" {
                git -C $WorkDir -c protocol.file.allow=always -c "submodule.$name.url=$((Join-Path $Mirror $path).Replace('\', '/'))" submodule update --init -- $path
            }
        }
    } else {
        Write-Host "Fetching ReXGlue $($baseline['SDK_TAG']) from $($baseline['SDK_REPO']) (network)..."
        Invoke-Native 'git clone' { git clone --branch $baseline['SDK_TAG'] --depth 1 --recurse-submodules --shallow-submodules --jobs 8 $baseline['SDK_REPO'] $WorkDir }
    }
}
$commit = "$(git -C $WorkDir rev-parse HEAD)".Trim()
if ($commit -ne $baseline['SDK_COMMIT']) { throw "$WorkDir is at $commit; expected $($baseline['SDK_COMMIT'])" }
Invoke-Native 'git checkout' { git -C $WorkDir checkout -- . }
Invoke-Native 'git clean' { git -C $WorkDir clean -fdq -e out }

# libmspack's symlinks, checked out as text files, replaced by their targets.
$mspack = Join-Path $WorkDir 'thirdparty\libmspack'
foreach ($line in (git -C $mspack ls-files -s)) {
    if ($line -notmatch '^120000 \S+ \d\t(.+)$') { continue }
    $file = Join-Path $mspack $Matches[1]
    $item = Get-Item -LiteralPath $file
    if ($item.LinkType -or $item.Length -gt 260) { continue }
    $target = Join-Path (Split-Path $file) (Get-Content -LiteralPath $file -Raw).Trim()
    if (Test-Path -LiteralPath $target -PathType Leaf) { Copy-Item -LiteralPath $target $file -Force }
}

$patches = @(Get-ChildItem -LiteralPath $patchDir -Filter '*.patch' | Where-Object { $_.Name -notlike '*.linux.patch' } |
    Sort-Object { $_.Name } -Culture '')
foreach ($patch in $patches) {
    Invoke-Native "git apply $($patch.Name)" { git -C $WorkDir apply $patch.FullName }
}
Write-Host "Applied $($patches.Count) patches."

$fullFlags = "$flags -ffile-prefix-map=$($WorkDir.Replace('\', '/'))=."
Push-Location $WorkDir
try {
    Invoke-Native 'ReXGlue configure' {
        & $cmake --preset win-amd64 `
            "-DCMAKE_C_COMPILER:FILEPATH=$(Join-Path $llvm 'clang.exe')" "-DCMAKE_CXX_COMPILER:FILEPATH=$(Join-Path $llvm 'clang++.exe')" `
            "-DCMAKE_LINKER:FILEPATH=$(Join-Path $llvm 'lld-link.exe')" "-DCMAKE_MAKE_PROGRAM:FILEPATH=$ninja" `
            "-DCMAKE_C_FLAGS=$fullFlags" "-DCMAKE_CXX_FLAGS=$fullFlags" '-DREXGPU_PGO_USE='
    }
    Invoke-Native 'ReXGlue build' { & $cmake --build 'out/build/win-amd64' --config Release --target $targets }
} finally { Pop-Location }

# Install: a copy of the base install with the three patched files.
if (-not (Test-Path -LiteralPath $Install)) { Copy-Item -LiteralPath $BaseInstall -Destination $Install -Recurse }
$built = Join-Path $WorkDir 'out\win-amd64\Release'
$stamp = [Collections.Generic.List[string]]::new()
foreach ($key in ($baseline.Keys | Sort-Object -Culture '')) { $stamp.Add("input baseline.$key=$($baseline[$key])") }
$stamp.Add("input build.flags=$flags")
$stamp.Add("input build.targets=$($targets -join ',')")
$stamp.Add('input build.pgo=off')
foreach ($patch in $patches) { $stamp.Add("input patch.$($patch.Name)=$((Get-FileHash -LiteralPath $patch.FullName).Hash)") }
foreach ($leaf in 'bin/rexruntime.dll', 'lib/rexruntime.lib', 'bin/rexgpu-xenos.dll') {
    $src = Join-Path $built (Split-Path $leaf -Leaf)
    $dest = Join-Path $Install $leaf
    Copy-Item -LiteralPath $src -Destination $dest -Force
    $stamp.Add("file $((Get-FileHash -LiteralPath $dest).Hash)  $leaf")
}
Remove-Item -LiteralPath (Join-Path $Install 'rexruntime-patch.txt') -ErrorAction SilentlyContinue
[IO.File]::WriteAllLines((Join-Path $Install 'rexruntime-patch-Release.txt'), $stamp)
Write-Host "Installed the patched runtime and GPU plugin into $Install"
