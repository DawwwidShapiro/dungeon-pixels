@echo off
echo ============================================
echo   TESTING DUNGEON PIXELS COMPILATION
echo ============================================
echo.

echo Checking if vcpkg is installed...
if not exist "C:\vcpkg" (
    echo Installing vcpkg...
    cd /d C:\
    git clone https://github.com/Microsoft/vcpkg.git
    cd vcpkg
    call bootstrap-vcpkg.bat
    vcpkg integrate install
) else (
    echo vcpkg found at C:\vcpkg
)

echo.
echo Installing SDL2 dependencies...
cd /d C:\vcpkg
vcpkg install sdl2:x64-windows sdl2-image:x64-windows sdl2-ttf:x64-windows sdl2-mixer:x64-windows

echo.
echo Building Dungeon Pixels...
cd /d "C:\Work\QoderProject\Dungeon Pixels"

if not exist "build" mkdir build
cd build

echo Running CMake configuration...
cmake .. -DCMAKE_TOOLCHAIN_FILE=C:/vcpkg/scripts/buildsystems/vcpkg.cmake -A x64

if %errorlevel% neq 0 (
    echo ❌ CMake configuration failed
    pause
    exit /b 1
)

echo Building the game...
cmake --build . --config Release

if %errorlevel% neq 0 (
    echo ❌ Build failed
    pause
    exit /b 1
)

echo.
echo ✅ BUILD SUCCESSFUL!
echo.
echo Game executable: build\Release\DungeonPixels.exe
echo.
echo Testing game launch...
cd Release
if exist "DungeonPixels.exe" (
    echo ✅ Game executable found!
    echo Starting game for 5 seconds...
    timeout /t 5 /nobreak > nul
    start /wait DungeonPixels.exe
) else (
    echo ❌ Game executable not found
)

echo.
echo Build test complete!
pause