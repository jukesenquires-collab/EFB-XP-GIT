@echo off
setlocal
title EFB-XP Setup

set "SOURCE=%~dp0"
if "%SOURCE:~-1%"=="\" set "SOURCE=%SOURCE:~0,-1%"
if exist "%SOURCE%\win_x64\EFB-XP.xpl" goto :source_ready
set "SOURCE=%~dp0build\package\EFB-XP"
if exist "%SOURCE%\win_x64\EFB-XP.xpl" goto :source_ready
echo Could not find the built EFB-XP package.
echo Put SETUP.bat beside the extracted EFB-XP folder, or run it from the source checkout after building.
goto :failed

:source_ready
set "XPLANE=%~1"
if not defined XPLANE (
    echo Close X-Plane before installing.
    set /p "XPLANE=Enter the X-Plane 12 folder path: "
)
set "XPLANE=%XPLANE:"=%"
if not defined XPLANE goto :failed

set "PLUGINS=%XPLANE%\Resources\plugins"
if not exist "%PLUGINS%\" (
    echo That folder does not contain Resources\plugins:
    echo %XPLANE%
    goto :failed
)

if not exist "%SOURCE%\win_x64\EFB-XP.xpl" goto :failed
if exist "%PLUGINS%\XPTablet\" (
    echo WARNING: XPTablet is already installed. Two tablet plugins may conflict.
    echo SETUP will not remove it; remove the old XPTablet folder yourself if needed.
)

echo.
echo Installing EFB-XP to:
echo %PLUGINS%\EFB-XP
robocopy "%SOURCE%" "%PLUGINS%\EFB-XP" /E /COPY:DAT /DCOPY:DAT /R:2 /W:2
set "COPY_RESULT=%ERRORLEVEL%"
if %COPY_RESULT% GEQ 8 (
    echo.
    echo Copy failed with Robocopy exit code %COPY_RESULT%.
    goto :failed
)

echo.
echo EFB-XP is installed. Start X-Plane 12 and find it in the Plugins menu.
pause
exit /b 0

:failed
echo.
echo Setup did not complete.
pause
exit /b 1
