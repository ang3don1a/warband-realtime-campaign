param(
    [string]$SdkDir = (Join-Path $PSScriptRoot '..\warband-sdk'),
    [string]$ToolchainBin = $env:WBSDK_TOOLCHAIN,
    [switch]$Test
)

$ErrorActionPreference = 'Stop'
$SdkDir = (Resolve-Path -LiteralPath $SdkDir).Path
$lib = Join-Path $SdkDir 'build\libwbsdk.a'
if (!(Test-Path -LiteralPath $lib)) { throw "Build warband-sdk first. Missing $lib" }

$compiler = 'i686-w64-mingw32-clang++.exe'
if ($ToolchainBin) { $compiler = Join-Path $ToolchainBin $compiler }
$out = Join-Path $PSScriptRoot 'build'
New-Item -ItemType Directory -Force -Path $out | Out-Null
$flags = @('-std=c++20', '-O2', '-Wall', '-Wextra', '-static', '-DNOMINMAX', '-DWIN32_LEAN_AND_MEAN', "-I$SdkDir\include")
& $compiler @flags -shared "$PSScriptRoot\src\plugin_main.cpp" $lib -ldbghelp -luser32 -o "$out\RealTimeCampaign.dll"
if ($LASTEXITCODE) { throw 'plugin build failed' }
Copy-Item -LiteralPath "$SdkDir\build\WarbandSdkLoader.exe" -Destination $out
if ($Test) {
    & $compiler @flags "$PSScriptRoot\tests\clock.cpp" -o "$out\clock-test.exe"
    if ($LASTEXITCODE) { throw 'test build failed' }
    & "$out\clock-test.exe"
    if ($LASTEXITCODE) { throw 'clock check failed' }
}
Write-Host "built $out\RealTimeCampaign.dll"
