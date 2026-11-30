$ErrorActionPreference = 'Stop'
$root = Split-Path $PSScriptRoot -Parent
$vswhere = Join-Path ([Environment]::GetFolderPath('ProgramFilesX86')) 'Microsoft Visual Studio/Installer/vswhere.exe'
$vsRoot = & $vswhere -version '[17.0,18.0)' -latest -products '*' -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath
if (!$vsRoot) { throw 'Visual Studio 2022 C++ tools were not found.' }
$msbuild = Join-Path $vsRoot 'MSBuild/Current/Bin/MSBuild.exe'
$output = Join-Path $root 'build/Portable/'
$intermediate = Join-Path $root 'build/obj/Portable/'
& $msbuild (Join-Path $root 'LUMEN.vcxproj') /t:Build /p:Configuration=Release /p:Platform=x64 "/p:OutDir=$output" "/p:IntDir=$intermediate" /p:NuGetAudit=false /nologo /v:minimal
if ($LASTEXITCODE -ne 0) { throw 'Game build failed.' }

Push-Location $root
try {
    $vcvars = Join-Path $vsRoot 'VC/Auxiliary/Build/vcvars64.bat'
    $testCommand = 'call "{0}" > nul && cl /nologo /EHsc /std:c++17 /utf-8 /I. /Fo:build\ /Fe:build\GameTests.exe tests\GameTests.cpp GameSession.cpp && build\GameTests.exe' -f $vcvars
    & cmd /d /s /c $testCommand
    if ($LASTEXITCODE -ne 0) { throw 'Gameplay verification failed.' }
}
finally { Pop-Location }

$numericRedists = Get-ChildItem (Join-Path $vsRoot 'VC/Redist/MSVC') -Directory | Where-Object { $_.Name -match '^\d+\.\d+\.\d+$' }
$redist = $numericRedists | Sort-Object { [version]$_.Name } -Descending | Select-Object -First 1
if (!$redist) { throw 'Visual C++ redistributable files were not found.' }
$crt = Join-Path $redist.FullName 'x64/Microsoft.VC143.CRT'
$crtFiles = Get-ChildItem -LiteralPath $crt -Filter '*.dll'
if (!$crtFiles) { throw 'x64 C++ runtime DLLs were not found.' }
$dx = Join-Path $root 'packages/Microsoft.DXSDK.D3DX.9.29.952.8'

$stage = Join-Path $root ('build/Package/' + [guid]::NewGuid().ToString('N'))
$portable = Join-Path $stage 'Lumen-Windows'
$source = Join-Path $stage 'Lumen-Source'
New-Item -ItemType Directory -Force $portable, $source, (Join-Path $portable 'licenses') | Out-Null
Copy-Item -LiteralPath (Join-Path $output 'LUMEN.exe') -Destination $portable
Get-ChildItem -LiteralPath $output -Filter '*.dll' | Copy-Item -Destination $portable
$crtFiles | Copy-Item -Destination $portable
Copy-Item -LiteralPath (Join-Path $root 'resource') -Destination $portable -Recurse
Copy-Item -LiteralPath (Join-Path $root 'ResourceList.md') -Destination $portable

$guide = @'
LUMEN 실행 안내

ZIP 전체를 압축 해제한 뒤 LUMEN.exe를 더블클릭하세요.
Windows 10/11 x64용입니다. DLL과 resource 폴더를 함께 유지하세요.

Enter  시작 / 다음 장면 / 재시작 / 엔딩 완료
Space  점프 / 공중에서 한 번 더 눌러 더블 점프
아래 방향키 또는 S  슬라이드
Esc 또는 P  일시정지 / 재개
H  타이틀에서 조작 설명
M  소리 켜기 / 끄기
R  타이틀
F10  종료

늪지 동굴 → 용암 동굴 → 버려진 도시 → 초원의 4개 구간을 달립니다.
가시와 덫은 점프, 연기와 비행 장애물은 슬라이드,
용암과 구덩이는 더블 점프로 피하세요.
각 구간은 약 48초입니다. 조각을 모으면 점수가 올라갑니다.
실패하면 현재 구간부터 다시 시작하며 이전 구간의 조각은 유지됩니다.

마지막 방의 입력칸에는 한글과 영문을 최대 80자 입력할 수 있습니다.
한글 조합을 확정한 뒤 Enter를 누르면 엔딩으로 이어집니다.
빈 답으로 완료하면 기본 문장이 들어갑니다.
입력한 답은 게임 종료 시 사라지고, 최고점은 best-score.txt에 저장됩니다.

게임 화면 문구는 한글입니다.
임시 PNG 그래픽과 WAV 효과음은 직접 제작했습니다.
resource/image와 resource/sound에서 파일명을 유지하고 교체하세요.
player_run.png는 64x64 프레임 4개가 가로로 배열된 이미지입니다.
자세한 파일 규격은 ResourceList.md에 있습니다.
'@
[IO.File]::WriteAllText((Join-Path $portable '사용안내.txt'), $guide, [Text.UTF8Encoding]::new($true))
Copy-Item -LiteralPath (Join-Path $dx 'LICENSE.txt') -Destination (Join-Path $portable 'licenses/DirectX-LICENSE.txt')
Copy-Item -LiteralPath (Join-Path $dx 'NOTICE.md') -Destination (Join-Path $portable 'licenses/DirectX-NOTICE.md')
Copy-Item -LiteralPath (Join-Path $root 'licenses/glc2d-MIT.txt') -Destination (Join-Path $portable 'licenses')
Copy-Item -LiteralPath (Join-Path $vsRoot 'Licenses/1042/Redist.txt') -Destination (Join-Path $portable 'licenses/VisualStudio-Redist.txt')

$sourceFiles = @('CApplication.cpp','GameSession.cpp','GameSession.h','GameView.cpp','GameView.h',
    'GameAudio.cpp','GameAudio.h','LUMEN.vcxproj','LUMEN.sln','KoreanFont.h','Generate-KoreanFont.ps1','packages.config','README.md','ResourceList.md','.gitignore')
foreach ($name in $sourceFiles) { Copy-Item -LiteralPath (Join-Path $root $name) -Destination $source }
foreach ($name in @('resource','tools','tests','licenses','packages')) {
    Copy-Item -LiteralPath (Join-Path $root $name) -Destination $source -Recurse
}
$releaseFolder = Join-Path $root 'releases'
New-Item -ItemType Directory -Force $releaseFolder | Out-Null
Compress-Archive -LiteralPath $portable -DestinationPath (Join-Path $releaseFolder 'Lumen-Windows.zip') -Force
Compress-Archive -LiteralPath $source -DestinationPath (Join-Path $releaseFolder 'Lumen-Source.zip') -Force
$readyFolder = Join-Path $releaseFolder 'Lumen-Windows'
New-Item -ItemType Directory -Force $readyFolder | Out-Null
Get-ChildItem -LiteralPath $portable | Copy-Item -Destination $readyFolder -Recurse -Force
Get-ChildItem -LiteralPath $releaseFolder -Filter '*.zip' | Select-Object Name,Length
