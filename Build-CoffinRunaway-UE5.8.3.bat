@echo off
setlocal
set "PROJECT=%~dp0CoffinRunaway.uproject"
if not defined UE_58_ROOT set "UE_58_ROOT=C:\Program Files\Epic Games\UE_5.8"
set "BUILD=%UE_58_ROOT%\Engine\Build\BatchFiles\Build.bat"
if not exist "%BUILD%" (
  echo Could not find UnrealBuildTool at:
  echo   "%BUILD%"
  echo Set UE_58_ROOT to your Unreal Engine 5.8.3 installation folder.
  pause
  exit /b 1
)
echo Building CoffinRunawayEditor for Unreal Engine 5.8.3...
call "%BUILD%" CoffinRunawayEditor Win64 Development "%PROJECT%" -WaitMutex
set "RESULT=%ERRORLEVEL%"
if not "%RESULT%"=="0" (
  echo.
  echo BUILD FAILED. Copy the FIRST compiler error above.
) else (
  echo.
  echo BUILD SUCCEEDED. You can now open CoffinRunaway.uproject.
)
pause
exit /b %RESULT%
