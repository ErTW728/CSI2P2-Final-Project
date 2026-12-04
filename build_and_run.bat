@echo off
setlocal

rem Always run from the SourceCode directory.
cd /d "%~dp0"

rem Use the MinGW compiler bundled with this project.
set "PATH=%~dp0..\MinGW\bin;%PATH%"

echo [1/2] Compiling the game...
mingw32-make debug

if errorlevel 1 (
    echo.
    echo Compilation failed. Check the error messages above.
    pause
    exit /b 1
)

echo.
echo [2/2] Starting the game...
if /I "%~1"=="--test" (
    game.exe --test
) else (
    game.exe
)

endlocal
