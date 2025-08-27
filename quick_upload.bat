@echo off
echo ===============================================
echo   БЫСТРАЯ ЗАГРУЗКА НА GITHUB
echo ===============================================
echo.

echo Шаг 1: Проверяем Git...
git --version
if %ERRORLEVEL% NEQ 0 (
    echo ОШИБКА: Git не установлен!
    pause
    exit /b 1
)

echo.
echo Шаг 2: Настраиваем remote...
git remote remove origin 2>nul
git remote add origin https://github.com/DawwwidShapiro/dungeon-pixels.git

echo.
echo Шаг 3: Проверяем статус...
git status

echo.
echo Шаг 4: Добавляем новые файлы...
git add GITHUB_UPLOAD_GUIDE.md quick_upload.bat

echo.
echo Шаг 5: Коммит...
git commit -m "Add GitHub upload documentation and scripts"

echo.
echo Шаг 6: Загружаем на GitHub...
echo Это может потребовать аутентификации GitHub...
git push -u origin main

if %ERRORLEVEL% EQU 0 (
    echo.
    echo ===============================================
    echo   ✅ УСПЕШНО ЗАГРУЖЕНО!
    echo ===============================================
    echo.
    echo Репозиторий: https://github.com/DawwwidShapiro/dungeon-pixels
    echo.
    start https://github.com/DawwwidShapiro/dungeon-pixels
) else (
    echo.
    echo ===============================================
    echo   ❌ ОШИБКА ЗАГРУЗКИ
    echo ===============================================
    echo.
    echo Возможные решения:
    echo 1. Создайте репозиторий на GitHub: https://github.com/new
    echo 2. Используйте GitHub Desktop
    echo 3. Настройте Git credentials
    echo.
    echo Смотрите GITHUB_UPLOAD_GUIDE.md для подробностей
)

echo.
pause