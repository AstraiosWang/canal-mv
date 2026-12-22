@echo off
setlocal
cd /d "%~dp0"
if /i "%VSCMD_ARG_TGT_ARCH%"=="x64" goto compile
set "FINDER=%ProgramFiles(x86)%\Microsoft Visual Studio\Installer\vswhere.exe"
if not exist "%FINDER%" goto missing
for /f "usebackq tokens=*" %%i in (`"%FINDER%" -latest -products * -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath`) do set "VSROOT=%%i"
if not defined VSROOT goto missing
call "%VSROOT%\VC\Auxiliary\Build\vcvars64.bat"
if errorlevel 1 exit /b 1
:compile
if not exist build mkdir build
cl /nologo /O2 /fp:fast /EHsc /std:c++17 /utf-8 /arch:AVX2 /Fo:build\score.obj /Fe:build\score.exe film.cpp d3d11.lib dxgi.lib d3dcompiler.lib
exit /b %errorlevel%
:missing
echo Install MSVC x64 and Windows SDK or use an x64 developer command prompt. 1>&2
exit /b 1
