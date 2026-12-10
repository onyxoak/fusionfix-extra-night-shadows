@echo off
setlocal
where cl >nul 2>&1
if errorlevel 1 exit /b 1
if not exist "%~dp0..\..\build-compat394" mkdir "%~dp0..\..\build-compat394"
cl /nologo /std:c++latest /EHsc /W4 /WX /UNDEBUG /MT "%~dp0TestNativeSubmission394.cpp" /Fe:"%~dp0..\..\build-compat394\TestNativeSubmission394.exe" /Fo:"%~dp0..\..\build-compat394\TestNativeSubmission394.obj" /link bcrypt.lib
exit /b %errorlevel%
