@echo off
setlocal
where cl >nul 2>&1
if errorlevel 1 exit /b 1
if not exist "%~dp0..\..\build-compat391" mkdir "%~dp0..\..\build-compat391"
cl /nologo /std:c++latest /EHsc /W4 /WX /MT "%~dp0InspectFusion391.cpp" /Fe:"%~dp0..\..\build-compat391\InspectFusion391.exe" /Fo:"%~dp0..\..\build-compat391\InspectFusion391.obj" /link bcrypt.lib
exit /b %errorlevel%
