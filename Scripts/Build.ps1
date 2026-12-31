#Requires -Version 7.4

$ErrorActionPreference = 'Stop'
$PSNativeCommandUseErrorActionPreference = $true

if ($IsWindows)
{
    $env:PATH += ";${env:ProgramFiles(x86)}\Microsoft Visual Studio\Installer"
    $buildTools = 'Microsoft.VisualStudio.Component.VC.Tools.x86.x64'
    $visualStudio = vswhere -latest -products * -requires $buildTools -property installationPath

    if (-not $visualStudio)
    {
        throw 'Visual Studio with the C++ build tools is not installed. Please install it and try again.'
    }

    & "$visualStudio\Common7\Tools\Launch-VsDevShell.ps1" -Arch amd64 -HostArch amd64 -SkipAutomaticLocation | Out-Null
    $env:PATH = "$visualStudio\VC\Tools\Llvm\x64\bin;$env:PATH"
    $env:CXX = 'cl'
}

Push-Location (Split-Path $PSScriptRoot)

try
{
    foreach ($preset in 'Release', 'Tidy')
    {
        cmake --preset $preset
        cmake --build --preset $preset
    }
}
finally
{
    Pop-Location
}