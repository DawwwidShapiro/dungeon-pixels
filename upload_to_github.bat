@echo off
echo ===============================================
echo   ЗАГРУЗКА DUNGEON PIXELS НА GITHUB
echo ===============================================
echo.
echo Загружаем полный проект на GitHub...
echo.

REM Проверяем, что мы в правильной директории
if not exist "src\main.cpp" (
    echo ОШИБКА: Файл src\main.cpp не найден!
    echo Убедитесь, что вы запускаете скрипт из корневой папки проекта.
    pause
    exit /b 1
)

echo Проверяем статус Git...
git status

echo.
echo Загружаем на GitHub...
git push -u origin main

if %ERRORLEVEL% EQU 0 (
    echo.
    echo ===============================================
    echo   УСПЕШНО ЗАГРУЖЕНО НА GITHUB!
    echo ===============================================
    echo.
    echo Ваш проект доступен по адресу:
    echo https://github.com/DawwwidShapiro/dungeon-pixels
    echo.
    echo Что загружено:
    echo ✓ Полный исходный код игры
    echo ✓ Готовый к запуску executable файл
    echo ✓ Все необходимые DLL библиотеки
    echo ✓ Подробная документация
    echo ✓ Инструкции по сборке
    echo ✓ Скрипт для быстрого запуска игры
    echo.
    echo Игроки могут скачать и сразу играть!
) else (
    echo.
    echo ОШИБКА при загрузке на GitHub!
    echo Возможные причины:
    echo 1. Репозиторий еще не создан на GitHub
    echo 2. Нужна аутентификация GitHub
    echo 3. Проблемы с сетью
    echo.
    echo Решения:
    echo 1. Создайте репозиторий: https://github.com/new
    echo 2. Настройте Git credentials
    echo 3. Попробуйте через GitHub Desktop
)

echo.
pause