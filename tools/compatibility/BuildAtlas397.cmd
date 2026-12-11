@echo off
setlocal
where cl >nul 2>&1
if errorlevel 1 exit /b 1
if not exist "%~dp0..\..\build-compat397" mkdir "%~dp0..\..\build-compat397"
cl /nologo /std:c++latest /EHsc /W4 /WX /UNDEBUG /MT "%~dp0TestNativeAtlas397.cpp" /Fe:"%~dp0..\..\build-compat397\TestNativeAtlas397.exe" /Fo:"%~dp0..\..\build-compat397\TestNativeAtlas397.obj" /link bcrypt.lib
exit /b %errorlevel%
