@echo off
echo ============================================
echo   УСТАНОВКА SDL2 ДЛЯ DUNGEON PIXELS
echo ============================================
echo.

echo Шаг 1: Установка vcpkg...
if not exist "C:\vcpkg" (
    echo Скачиваем vcpkg в C:\vcpkg...
    cd /d C:\
    git clone https://github.com/Microsoft/vcpkg.git
    if %errorlevel% neq 0 (
        echo ❌ Ошибка скачивания vcpkg
        pause
        exit /b 1
    )
    
    echo Инициализируем vcpkg...
    cd vcpkg
    call bootstrap-vcpkg.bat
    if %errorlevel% neq 0 (
        echo ❌ Ошибка инициализации vcpkg
        pause
        exit /b 1
    )
) else (
    echo ✅ vcpkg уже установлен
    cd /d C:\vcpkg
)

echo.
echo Шаг 2: Установка SDL2 пакетов...
echo Это может занять несколько минут...

vcpkg install sdl2:x64-windows
if %errorlevel% neq 0 (
    echo ❌ Ошибка установки SDL2
    pause
    exit /b 1
)

vcpkg install sdl2-image:x64-windows
if %errorlevel% neq 0 (
    echo ❌ Ошибка установки SDL2_image
    pause
    exit /b 1
)

vcpkg install sdl2-ttf:x64-windows
if %errorlevel% neq 0 (
    echo ❌ Ошибка установки SDL2_ttf
    pause
    exit /b 1
)

vcpkg install sdl2-mixer:x64-windows
if %errorlevel% neq 0 (
    echo ❌ Ошибка установки SDL2_mixer
    pause
    exit /b 1
)

echo.
echo Шаг 3: Интеграция с Visual Studio...
vcpkg integrate install

echo.
echo ✅ SDL2 УСТАНОВЛЕН УСПЕШНО!
echo.
echo Теперь можно собрать полную игру:
echo.
echo cd "C:\Work\QoderProject\Dungeon Pixels"
echo mkdir build_full ^&^& cd build_full
echo cmake .. -DCMAKE_TOOLCHAIN_FILE=C:/vcpkg/scripts/buildsystems/vcpkg.cmake
echo cmake --build . --config Release
echo.
echo Готово! Игра будет в build_full\Release\DungeonPixels.exe
echo.
pause