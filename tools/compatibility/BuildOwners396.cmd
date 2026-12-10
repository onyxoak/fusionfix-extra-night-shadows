@echo off
setlocal
where cl >nul 2>&1
if errorlevel 1 exit /b 1
if not exist "%~dp0..\..\build-compat396" mkdir "%~dp0..\..\build-compat396"
cl /nologo /std:c++latest /EHsc /W4 /WX /UNDEBUG /MT "%~dp0TestNativeOwners396.cpp" /Fe:"%~dp0..\..\build-compat396\TestNativeOwners396.exe" /Fo:"%~dp0..\..\build-compat396\TestNativeOwners396.obj" /link bcrypt.lib
exit /b %errorlevel%
