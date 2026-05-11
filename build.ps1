# =====================================================================
#  build.ps1 — Build script para Windows
# =====================================================================

$CXX = "g++"
$CXXFLAGS = "-O0 -std=c++17 -Wall -Wextra -Isrc/"
$BUILDDIR = "build"
$SRCDIR = "src"
$TARGET = "$BUILDDIR\benchmark.exe"

$SRCS = @("main.cpp", "geracao.cpp", "ordenacao.cpp", "busca.cpp", "relatorio.cpp", "runner.cpp")

# Criar diretório build
if (-not (Test-Path $BUILDDIR)) {
    New-Item -ItemType Directory -Path $BUILDDIR | Out-Null
}

# Compilar
Write-Host "Compilando..." -ForegroundColor Cyan
$objs = @()
foreach ($src in $SRCS) {
    $srcPath = "$SRCDIR\$src"
    $objPath = "$BUILDDIR\$($src -replace '.cpp$', '.o')"
    $objs += $objPath
    
    Write-Host "  Compilando $src..."
    & $CXX $CXXFLAGS.Split() -c $srcPath -o $objPath
    
    if ($LASTEXITCODE -ne 0) {
        Write-Host "Erro ao compilar $src" -ForegroundColor Red
        exit 1
    }
}

# Linkar
Write-Host "Linkando..." -ForegroundColor Cyan
& $CXX $CXXFLAGS.Split() -o $TARGET $objs

if ($LASTEXITCODE -ne 0) {
    Write-Host "Erro ao linkar" -ForegroundColor Red
    exit 1
}

Write-Host "Compilacao concluida: $TARGET" -ForegroundColor Green

# Se executar com argumento 'run'
if ($args -contains "run") {
    Write-Host "Executando..."
    & $TARGET
}
