@echo off
setlocal
set "PROJECT=%~dp0ArcaneChronicles.uproject"
if not "%~1"=="" set "UE_ROOT=%~1"
if not defined UE_ROOT set "UE_ROOT=C:\Program Files\Epic Games\UE_5.5"
if not exist "%UE_ROOT%\Engine\Build\BatchFiles\Build.bat" (
  echo Unreal Engine 5.5 not found. Pass the Unreal install directory as the first argument.
  echo Example: BuildAndOpen.bat "D:\Epic Games\UE_5.5"
  exit /b 1
)
call "%UE_ROOT%\Engine\Build\BatchFiles\Build.bat" ArcaneChroniclesEditor Win64 Development -Project="%PROJECT%" -WaitMutex
if errorlevel 1 (
  echo Build failed. Install Visual Studio 2022 C++ and check the build output.
  exit /b 1
)
start "Arcane Chronicles" "%UE_ROOT%\Engine\Binaries\Win64\UnrealEditor.exe" "%PROJECT%"
