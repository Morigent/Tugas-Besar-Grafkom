@echo off
REM ============================================================
REM build.bat
REM Compile dan jalankan Program Grafika Komputer
REM Membutuhkan: MinGW-w64 (GCC untuk Windows)
REM ============================================================

echo.
echo  ============================================================
echo   Program Grafika Komputer - Build Script
echo  ============================================================
echo.

REM -- Cek apakah gcc tersedia --
where gcc >nul 2>&1
if %ERRORLEVEL% NEQ 0 (
    echo  [GAGAL] gcc tidak ditemukan di PATH.
    echo.
    echo  Silakan install MinGW-w64:
    echo    1. Download MSYS2 dari: https://www.msys2.org/
    echo    2. Jalankan:  pacman -S mingw-w64-x86_64-gcc
    echo    3. Tambahkan ke PATH: C:\msys64\mingw64\bin
    echo.
    echo  ATAU download MinGW langsung:
    echo    https://github.com/niXman/mingw-builds-binaries/releases
    echo.
    pause
    exit /b 1
)

echo  [OK] GCC ditemukan:
gcc --version | head -1
echo.

REM -- Buat folder output jika belum ada --
if not exist output mkdir output

REM -- Compile --
echo  [Build] Mengcompile semua modul...
gcc -Wall -Wextra -std=c99 -O2 ^
    main.c ^
    bmp_writer.c ^
    circle_algo.c ^
    line_algo.c ^
    clipping.c ^
    color_convert.c ^
    -o grafkom.exe ^
    -lm

if %ERRORLEVEL% NEQ 0 (
    echo.
    echo  [GAGAL] Compile gagal! Cek error di atas.
    pause
    exit /b 1
)

echo  [OK] Compile berhasil: grafkom.exe
echo.
echo  ============================================================
echo   Menjalankan program...
echo  ============================================================
echo.

grafkom.exe

echo.
echo  ============================================================
echo   Selesai!
echo   Cek folder output\ untuk file BMP hasil render.
echo  ============================================================
echo.
pause
