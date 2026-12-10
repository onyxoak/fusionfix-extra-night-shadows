@echo off
setlocal
where cl >nul 2>&1
if errorlevel 1 exit /b 1
if not exist "%~dp0..\..\build-compat392" mkdir "%~dp0..\..\build-compat392"
cl /nologo /std:c++20 /O2 /MT /W4 /WX /EHsc "%~dp0AcceptShaderDevice392.cpp" /Fe:"%~dp0..\..\build-compat392\AcceptShaderDevice392.exe" /Fo:"%~dp0..\..\build-compat392\AcceptShaderDevice392.obj" user32.lib /link /INCREMENTAL:NO
exit /b %errorlevel%
