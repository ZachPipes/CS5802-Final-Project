@echo off
setlocal
cd /d "%~dp0"
set "out=build\cuda"
if /i "%~1"=="run" goto run
if /i "%~1"=="compile" (set "target=nbody_objects") else if /i "%~1"=="build" (set "target=nbody") else if /i "%~1"=="all" (set "target=run") else (
    echo Usage: cuda.cmd compile ^| build ^| run ^| all
    exit /b 2
)
call "%ProgramFiles%\Microsoft Visual Studio\18\Community\VC\Auxiliary\Build\vcvars64.bat" -vcvars_ver=14.40 || exit /b 1
rem The installed 14.40 toolset lacks x64 runtime libraries. Use the newer runtime.
set "LIB=%VSINSTALLDIR%VC\Tools\MSVC\14.50.35717\lib\x64;%LIB%"
set "PATH=%USERPROFILE%\.dev\ninja;%PATH%"
cmake --fresh -S . -B "%out%" -G Ninja -DCMAKE_BUILD_TYPE=Release -DCMAKE_CUDA_ARCHITECTURES=86 || exit /b 1
cmake --build "%out%" --target %target%
exit /b %errorlevel%

:run
if not exist "%out%\nbody.exe" (
    echo No executable yet. Build the project first.
    exit /b 1
)
"%out%\nbody.exe"
exit /b %errorlevel%


