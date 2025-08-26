@echo off
echo ========================================
echo   DUNGEON PIXELS - ПОЛНАЯ СБОРКА ИГРЫ
echo ========================================
echo.

echo Проверяем наличие необходимых инструментов...

REM Проверяем CMake
cmake --version >nul 2>&1
if %errorlevel%==0 (
    echo ✅ CMake найден
) else (
    echo ❌ CMake не найден. Установите CMake с https://cmake.org/
    pause
    exit /b 1
)

REM Проверяем Git
git --version >nul 2>&1
if %errorlevel%==0 (
    echo ✅ Git найден
) else (
    echo ❌ Git не найден. Установите Git с https://git-scm.com/
    pause
    exit /b 1
)

echo.
echo Выберите способ установки SDL2:
echo.
echo 1. Автоматическая установка через vcpkg (рекомендуется)
echo 2. Использовать предустановленный vcpkg
echo 3. Ручная установка (потребуется скачать SDL2 вручную)
echo 4. Сборка демо-версии (без SDL2, только структура)
echo.
set /p choice="Ваш выбор (1-4): "

if "%choice%"=="1" goto :install_vcpkg
if "%choice%"=="2" goto :use_existing_vcpkg
if "%choice%"=="3" goto :manual_install
if "%choice%"=="4" goto :demo_build
echo Неверный выбор!
pause
exit /b 1

:install_vcpkg
echo.
echo Устанавливаем vcpkg...
if not exist "C:\vcpkg" (
    cd /d C:\
    git clone https://github.com/Microsoft/vcpkg.git
    cd vcpkg
    call bootstrap-vcpkg.bat
) else (
    echo vcpkg уже установлен в C:\vcpkg
    cd /d C:\vcpkg
)

echo.
echo Устанавливаем SDL2 пакеты...
vcpkg install sdl2:x64-windows
vcpkg install sdl2-image:x64-windows  
vcpkg install sdl2-ttf:x64-windows
vcpkg install sdl2-mixer:x64-windows

echo.
echo Интегрируем vcpkg с Visual Studio...
vcpkg integrate install

set VCPKG_ROOT=C:\vcpkg
goto :build_game

:use_existing_vcpkg
echo.
set /p vcpkg_path="Введите путь к vcpkg (например, C:\vcpkg): "
if not exist "%vcpkg_path%\vcpkg.exe" (
    echo ❌ vcpkg не найден по указанному пути!
    pause
    exit /b 1
)
set VCPKG_ROOT=%vcpkg_path%
goto :build_game

:manual_install
echo.
echo РУЧНАЯ УСТАНОВКА SDL2:
echo.
echo 1. Скачайте следующие файлы с https://www.libsdl.org:
echo    - SDL2-devel-2.28.5-VC.zip
echo    - SDL2_image-devel-2.6.3-VC.zip
echo    - SDL2_ttf-devel-2.0.15-VC.zip
echo    - SDL2_mixer-devel-2.0.4-VC.zip
echo.
echo 2. Распакуйте их в C:\SDL2\
echo.
echo 3. Добавьте в переменную PATH:
echo    C:\SDL2\SDL2-2.28.5\lib\x64
echo    C:\SDL2\SDL2_image-2.6.3\lib\x64
echo    C:\SDL2\SDL2_ttf-2.0.15\lib\x64
echo    C:\SDL2\SDL2_mixer-2.0.4\lib\x64
echo.
set /p ready="Готово? (y/n): "
if /i "%ready%"=="y" goto :build_manual
echo Установка прервана.
pause
exit /b 1

:demo_build
echo.
echo Собираем демо-версию без SDL2...
if not exist build_demo mkdir build_demo
cd build_demo

echo cmake_minimum_required(VERSION 3.16) > CMakeLists.txt
echo project(DungeonPixelsDemo) >> CMakeLists.txt
echo set(CMAKE_CXX_STANDARD 17) >> CMakeLists.txt
echo add_executable(DungeonPixelsDemo ../demo.cpp) >> CMakeLists.txt

cmake .
cmake --build . --config Release

if exist "Release\DungeonPixelsDemo.exe" (
    echo.
    echo ✅ Демо собрано успешно!
    echo Запуск демо...
    Release\DungeonPixelsDemo.exe
) else if exist "DungeonPixelsDemo.exe" (
    echo.
    echo ✅ Демо собрано успешно!
    echo Запуск демо...
    DungeonPixelsDemo.exe
) else (
    echo ❌ Ошибка сборки демо
)
goto :end

:build_game
echo.
echo Собираем полную игру...
cd /d "%~dp0"

if not exist build mkdir build
cd build

if defined VCPKG_ROOT (
    echo Используем vcpkg: %VCPKG_ROOT%
    cmake .. -DCMAKE_TOOLCHAIN_FILE=%VCPKG_ROOT%/scripts/buildsystems/vcpkg.cmake
) else (
    cmake ..
)

if %errorlevel%==0 (
    echo ✅ CMake конфигурация успешна!
    echo Собираем проект...
    cmake --build . --config Release
    
    if %errorlevel%==0 (
        echo.
        echo ✅ ИГРА СОБРАНА УСПЕШНО!
        echo.
        if exist "Release\DungeonPixels.exe" (
            echo Игра находится в: build\Release\DungeonPixels.exe
            echo.
            echo Хотите запустить игру сейчас? (y/n)
            set /p run_game=""
            if /i "%run_game%"=="y" (
                cd Release
                echo Запуск Dungeon Pixels...
                DungeonPixels.exe
            )
        ) else (
            echo Исполняемый файл не найден. Проверьте папку build.
        )
    ) else (
        echo ❌ Ошибка сборки проекта
        goto :troubleshoot
    )
) else (
    echo ❌ Ошибка конфигурации CMake
    goto :troubleshoot
)
goto :end

:build_manual
echo.
echo Собираем с ручной установкой SDL2...
cd /d "%~dp0"

if not exist build mkdir build
cd build

set SDL2_DIR=C:\SDL2\SDL2-2.28.5
cmake ..
cmake --build . --config Release

goto :check_result

:troubleshoot
echo.
echo ==========================================
echo   УСТРАНЕНИЕ ПРОБЛЕМ
echo ==========================================
echo.
echo Возможные решения:
echo.
echo 1. SDL2 не найден:
echo    - Убедитесь, что vcpkg правильно установлен
echo    - Проверьте путь к SDL2 библиотекам
echo.
echo 2. Ошибки компиляции:
echo    - Проверьте, что Visual Studio установлена
echo    - Попробуйте запустить из Developer Command Prompt
echo.
echo 3. Отсутствующие файлы:
echo    - Убедитесь, что все исходные файлы на месте
echo    - Проверьте, что CMakeLists.txt существует
echo.
echo 4. Если ничего не помогает:
echo    - Попробуйте демо-версию (вариант 4)
echo    - Или соберите вручную через Visual Studio
echo.

:end
echo.
echo Сборка завершена.
echo Документация находится в README.md
echo.
pause