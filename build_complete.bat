@echo off
echo ========================================
echo   DUNGEON PIXELS - COMPLETE BUILD
echo ========================================
echo.

echo Step 1: Installing vcpkg to C:\vcpkg...
if not exist "C:\vcpkg" (
    cd /d C:\
    git clone https://github.com/Microsoft/vcpkg.git
    cd vcpkg
    call bootstrap-vcpkg.bat
) else (
    echo vcpkg already exists
    cd /d C:\vcpkg
)

echo.
echo Step 2: Installing SDL2 packages...
echo This may take a few minutes...
vcpkg install sdl2:x64-windows
vcpkg install sdl2-image:x64-windows
vcpkg install sdl2-ttf:x64-windows
vcpkg install sdl2-mixer:x64-windows

echo.
echo Step 3: Integrating with Visual Studio...
vcpkg integrate install

echo.
echo Step 4: Building the game...
cd /d "C:\Work\QoderProject\Dungeon Pixels"

if not exist build_final mkdir build_final
cd build_final

cmake .. -DCMAKE_TOOLCHAIN_FILE=C:/vcpkg/scripts/buildsystems/vcpkg.cmake
cmake --build . --config Release

if exist "Release\DungeonPixels.exe" (
    echo.
    echo ========================================
    echo   SUCCESS! GAME IS READY!
    echo ========================================
    echo.
    echo Game location: build_final\Release\DungeonPixels.exe
    echo.
    echo Controls:
    echo   WASD/Arrows - Move player
    echo   Space - Sword attack
    echo   I/Tab - Inventory
    echo   ESC - Menu
    echo.
    set /p run="Run the game now? (y/n): "
    if /i "%run%"=="y" (
        cd Release
        DungeonPixels.exe
    )
) else (
    echo Build completed but executable not found
    echo Check build_final folder for results
)

echo.
pause