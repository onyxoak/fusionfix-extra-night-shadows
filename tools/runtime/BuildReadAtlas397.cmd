@echo off
setlocal
where cl >nul 2>&1
if errorlevel 1 exit /b 1
if not exist "%~dp0..\..\build-runtime397" mkdir "%~dp0..\..\build-runtime397"
cl /nologo /std:c++latest /EHsc /W4 /WX /MT "%~dp0ReadNativeAtlas397.cpp" /Fe:"%~dp0..\..\build-runtime397\ReadNativeAtlas397.exe" /Fo:"%~dp0..\..\build-runtime397\ReadNativeAtlas397.obj" /link bcrypt.lib psapi.lib
exit /b %errorlevel%
