# ============================================================================
#  JAWBRQR — LEX EDITION   ·   Compilation native Windows (Visual Studio 2022)
#  Produit : JAWBRQR.exe (standalone) + JAWBRQR.vst3 (plugin)
# ----------------------------------------------------------------------------
#  Utilisation :
#     powershell -NoProfile -ExecutionPolicy Bypass -File .\BUILD_WINDOWS.ps1
#
#  Le script doit se trouver dans un dossier contenant :
#     CMakeLists.txt
#     Source\
#     JUCE\          <- JUCE 8.0.6 (complet)
# ============================================================================

$ErrorActionPreference = 'Stop'
$root = Split-Path -Parent $PSCommandPath
if (-not (Test-Path (Join-Path $root 'CMakeLists.txt'))) {
    $root = Split-Path -Parent $root
}

Write-Host ""
Write-Host "==================================================" -ForegroundColor Cyan
Write-Host "      JAWBRQR - LEX EDITION   ·   BUILD WINDOWS" -ForegroundColor Magenta
Write-Host "==================================================" -ForegroundColor Cyan

# --- 1. Visual Studio 2022 ---------------------------------------------------
Write-Host "[1/5] Recherche de Visual Studio 2022..." -ForegroundColor Yellow
$vswhere = "${env:ProgramFiles(x86)}\Microsoft Visual Studio\Installer\vswhere.exe"
if (-not (Test-Path $vswhere)) {
    Write-Host "  Visual Studio n'a pas ete trouve." -ForegroundColor Red
    Write-Host "  Installe 'Visual Studio 2022 Community' avec la charge" -ForegroundColor Red
    Write-Host "  'Developpement Desktop en C++'." -ForegroundColor Red
    exit 1
}

$vs = & $vswhere -latest -products * -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath
if (-not $vs) { Write-Host "  MSVC introuvable." -ForegroundColor Red; exit 1 }
Write-Host "  -> $vs" -ForegroundColor Green

$cmake = Join-Path $vs "Common7\IDE\CommonExtensions\Microsoft\CMake\CMake\bin\cmake.exe"
if (-not (Test-Path $cmake)) { $cmake = "cmake" }

# --- 2. JUCE -----------------------------------------------------------------
Write-Host "[2/5] Verification de JUCE..." -ForegroundColor Yellow
$juce = Join-Path $root 'JUCE'
if (-not (Test-Path (Join-Path $juce 'CMakeLists.txt'))) {
    Write-Host "  JUCE absent : telechargement de JUCE 8.0.6..." -ForegroundColor Yellow
    $zip = Join-Path $env:TEMP 'juce806.zip'
    curl.exe -fL --retry 3 -o $zip "https://github.com/juce-framework/JUCE/archive/refs/tags/8.0.6.zip"
    Expand-Archive -Path $zip -DestinationPath $env:TEMP -Force
    Move-Item (Join-Path $env:TEMP 'JUCE-8.0.6') $juce -Force
}
Write-Host "  -> $juce" -ForegroundColor Green

# --- 3. Configuration --------------------------------------------------------
Write-Host "[3/5] Configuration CMake..." -ForegroundColor Yellow
$build = Join-Path $root 'build'
& $cmake -S $root -B $build -G "Visual Studio 17 2022" -A x64 -DCMAKE_BUILD_TYPE=Release -DJUCE_DIR="$juce"
if ($LASTEXITCODE -ne 0) { Write-Host "  Echec de la configuration." -ForegroundColor Red; exit 1 }
Write-Host "  OK" -ForegroundColor Green

# --- 4. Compilation ----------------------------------------------------------
Write-Host "[4/5] Compilation Release (cela peut prendre 5 a 15 minutes)..." -ForegroundColor Yellow
& $cmake --build $build --config Release --target JAWBRQR_Standalone JAWBRQR_VST3 --parallel
if ($LASTEXITCODE -ne 0) { Write-Host "  Echec de la compilation." -ForegroundColor Red; exit 1 }

# --- 5. Rassembler les artefacts --------------------------------------------
Write-Host "[5/5] Rassemblement des fichiers..." -ForegroundColor Yellow
$rel = Join-Path $root 'Release'
if (-not (Test-Path $rel)) { New-Item -ItemType Directory -Path $rel | Out-Null }

$exe = Get-ChildItem $build -Recurse -Filter 'JAWBRQR.exe' -File |
       Where-Object { $_.FullName -like '*Standalone*' } | Select-Object -First 1
$vst = Get-ChildItem $build -Recurse -Directory -Filter 'JAWBRQR.vst3' |
       Select-Object -First 1

if ($exe) { Copy-Item $exe.FullName (Join-Path $rel 'JAWBRQR.exe') -Force }
if ($vst) {
    $dst = Join-Path $rel 'JAWBRQR.vst3'
    if (Test-Path $dst) { Remove-Item $dst -Recurse -Force }
    Copy-Item $vst.FullName $dst -Recurse -Force
}

Write-Host ""
Write-Host "==================================================" -ForegroundColor Green
Write-Host "  COMPILATION TERMINEE" -ForegroundColor Green
Write-Host "==================================================" -ForegroundColor Green
if ($exe) { Write-Host "  $(Join-Path $rel 'JAWBRQR.exe')" -ForegroundColor White }
if ($vst) { Write-Host "  $(Join-Path $rel 'JAWBRQR.vst3')" -ForegroundColor White }
Write-Host ""
Write-Host "  Pour installer : lance INSTALLER.bat (dossier parent)." -ForegroundColor Cyan
Write-Host ""

$r = Read-Host "Lancer le standalone maintenant ? (O/N)"
if ($r -eq 'O' -or $r -eq 'o') { Start-Process (Join-Path $rel 'JAWBRQR.exe') }

