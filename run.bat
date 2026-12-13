@echo off
cd /d "%~dp0"
if not exist data mkdir data

echo Compiling...
g++ -std=c++17 -Iinclude src\*.cpp -o StockExchange.exe
if errorlevel 1 (
    echo.
    echo BUILD FAILED. Fix the errors above.
    pause
    exit /b 1
)

echo Build OK. Running...
echo.
StockExchange.exe
echo.
pause