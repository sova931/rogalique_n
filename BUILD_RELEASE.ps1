$ErrorActionPreference = 'Stop'
$root = $PSScriptRoot
$project = Join-Path $root 'XYZRoguelike\XYZRoguelike.vcxproj'
$vswhere = Join-Path ${env:ProgramFiles(x86)} 'Microsoft Visual Studio\Installer\vswhere.exe'
if (Test-Path $vswhere) {
    $vs = & $vswhere -latest -products '*' -requires Microsoft.Component.MSBuild -property installationPath
    $msbuild = Join-Path $vs 'MSBuild\Current\Bin\MSBuild.exe'
} else {
    $msbuild = (Get-Command msbuild.exe -ErrorAction Stop).Source
}
if (-not (Test-Path $msbuild)) { throw 'MSBuild not found. Install VS 2022 Desktop development with C++.' }
& $msbuild $project /m /p:Configuration=Release /p:Platform=x64 /verbosity:minimal
if ($LASTEXITCODE -ne 0) { throw 'Release build failed.' }
$exe = Join-Path $root 'XYZRoguelike\x64\Release\XYZRoguelike.exe'
if (-not (Test-Path $exe)) { throw "Release EXE missing: $exe" }
$dist = Join-Path $root 'dist'
$folder = Join-Path $dist 'NightWatch-Release-x64'
New-Item -ItemType Directory -Force $folder | Out-Null
Copy-Item $exe (Join-Path $folder 'XYZRoguelike.exe') -Force
Copy-Item (Join-Path $root 'XYZRoguelike\Resources') (Join-Path $folder 'Resources') -Recurse -Force
$dll = Join-Path $root 'SFML\SFML-2.5.1\bin\openal32.dll'
if (-not (Test-Path $dll)) { $dll = Join-Path $root 'XYZRoguelike\openal32.dll' }
if (-not (Test-Path $dll)) { throw 'openal32.dll missing.' }
Copy-Item $dll (Join-Path $folder 'openal32.dll') -Force
'Запускайте XYZRoguelike.exe из этой папки. Управление и описание проекта приведены в README.md исходного репозитория.' | Set-Content (Join-Path $folder 'README.txt') -Encoding UTF8
$zip = Join-Path $dist 'NightWatch-Release-x64.zip'
if (Test-Path $zip) { Remove-Item $zip -Force }
Compress-Archive -Path (Join-Path $folder '*') -DestinationPath $zip
Write-Host "Ready: $zip"
