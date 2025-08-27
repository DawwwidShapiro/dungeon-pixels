@echo off
echo ===============================================
echo   DUNGEON PIXELS - BROWSER VERSION
echo ===============================================
echo.
echo Starting local web server...
echo.
echo Game will be available at:
echo http://localhost:8000
echo.
echo Controls:
echo - WASD/Arrow Keys: Move knight
echo - Space: Sword attack  
echo - Enter: Start game
echo - ESC: Menu
echo.
echo Close this window to stop the server.
echo.

cd web
python -m http.server 8000

if %ERRORLEVEL% NEQ 0 (
    echo.
    echo Python not found, trying alternative...
    echo.
    
    REM Try Node.js if available
    where node >nul 2>nul
    if %ERRORLEVEL% EQU 0 (
        echo Starting with Node.js...
        npx http-server -p 8000
    ) else (
        echo.
        echo No web server available!
        echo.
        echo Solutions:
        echo 1. Install Python: https://python.org
        echo 2. Install Node.js: https://nodejs.org
        echo 3. Or simply open web\index.html in browser
        echo.
        echo Manual method:
        echo - Open web\index.html in any browser
        echo - Game should work directly!
    )
)

pause