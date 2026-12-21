@echo off
rem Compila o MuEditor (x64) com Visual Studio (vcvars64.bat via vswhere). Saida: bin\MuEditor.exe
setlocal
cd /d "%~dp0"
set "VCVARS="
if exist "%ProgramFiles(x86)%\Microsoft Visual Studio\Installer\vswhere.exe" (
  for /f "usebackq delims=" %%I in (`"%ProgramFiles(x86)%\Microsoft Visual Studio\Installer\vswhere.exe" -all -products * -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath`) do (
    if not defined VCVARS if exist "%%I\VC\Auxiliary\Build\vcvars64.bat" set "VCVARS=%%I\VC\Auxiliary\Build\vcvars64.bat"
  )
)
if not defined VCVARS if exist "C:\Program Files\Microsoft Visual Studio\18\Enterprise\VC\Auxiliary\Build\vcvars64.bat" set "VCVARS=C:\Program Files\Microsoft Visual Studio\18\Enterprise\VC\Auxiliary\Build\vcvars64.bat"
if not defined VCVARS if exist "C:\Program Files\Microsoft Visual Studio\2022\Community\VC\Auxiliary\Build\vcvars64.bat" set "VCVARS=C:\Program Files\Microsoft Visual Studio\2022\Community\VC\Auxiliary\Build\vcvars64.bat"
if not defined VCVARS (
  echo ERRO: vcvars64.bat nao encontrado.
  exit /b 1
)
call "%VCVARS%" >nul || exit /b 1
if not exist bin mkdir bin
if not exist obj mkdir obj
set PUGI=..\..\zSources\Library\Pugixml\src
rc /nologo /fo"obj\app.res" src\app.rc || exit /b 1
cl /nologo /std:c++17 /O2 /MT /EHsc /W3 /utf-8 /DUNICODE /D_UNICODE /DNOMINMAX /D_CRT_SECURE_NO_WARNINGS ^
   /I"%PUGI%" /Isrc\compat src\main.cpp "%PUGI%\pugixml.cpp" obj\app.res /Fo"obj\\" /Fe"bin\MuEditor.exe" /link /SUBSYSTEM:WINDOWS /MANIFEST:EMBED || exit /b 1
if /i "%1"=="test" (
  cl /nologo /std:c++17 /O2 /MT /EHsc /W3 /utf-8 /DUNICODE /D_UNICODE /DNOMINMAX /D_CRT_SECURE_NO_WARNINGS ^
     /Isrc /I"%PUGI%" /Isrc\compat tests\tests.cpp "%PUGI%\pugixml.cpp" /Fo"obj\\" /Fe"bin\tests.exe" /link /SUBSYSTEM:CONSOLE user32.lib || exit /b 1
  bin\tests.exe || exit /b 1
)
endlocal
