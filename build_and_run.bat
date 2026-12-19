@echo off
setlocal

rem Always run from the SourceCode directory.
cd /d "%~dp0"

rem Prefer the course MinGW when it is next to SourceCode.
set "PATH=%~dp0..\MinGW\bin;%PATH%"

echo [1/2] Compiling the game...
if exist "..\MinGW\bin\make.exe" (
    "..\MinGW\bin\make.exe" debug
) else (
    where mingw32-make.exe >nul 2>&1
    if errorlevel 1 (
        make.exe debug
    ) else (
        mingw32-make.exe debug
    )
)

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
