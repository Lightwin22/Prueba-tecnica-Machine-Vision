
$ErrorActionPreference = "Stop"

# Ubicarse en la raiz del proyecto
Set-Location -Path $PSScriptRoot

# Localizar vcpkg
$vcpkgRoot = $env:VCPKG_ROOT

if ([string]::IsNullOrWhiteSpace($vcpkgRoot)) {
    throw "Debes definir la variable VCPKG_ROOT."
}

$toolchain = Join-Path $vcpkgRoot "scripts\buildsystems\vcpkg.cmake"

if (!(Test-Path $toolchain)) {
    throw "No se encontro vcpkg. Verifica VCPKG_ROOT."
}

# Configurar proyecto
cmake -S . -B build `
    -G "Visual Studio 17 2022" `
    -A x64 `
    "-DCMAKE_TOOLCHAIN_FILE=$toolchain" `
    "-DVCPKG_TARGET_TRIPLET=x64-windows"

if ($LASTEXITCODE -ne 0) {
    throw "Error al configurar CMake."
}

# Compilar
cmake --build build --config Release

if ($LASTEXITCODE -ne 0) {
    throw "Error durante la compilacion."
}

# Ejecutar
$executable = ".\build\Release\rs2m_segmenter.exe"

if (!(Test-Path $executable)) {
    throw "No se encontro el ejecutable."
}

& $executable

if ($LASTEXITCODE -ne 0) {
    throw "Error durante la ejecucion."
}

Write-Host "Pipeline completado correctamente."