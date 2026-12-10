@echo off
setlocal
where cl >nul 2>&1
if errorlevel 1 exit /b 1
set "SCENE394_OUT=%~dp0..\..\build-scene394"
if not exist "%SCENE394_OUT%" mkdir "%SCENE394_OUT%"
cd /d "%SCENE394_OUT%"
lib /nologo /machine:x86 /def:"%~dp0ScriptHook.def" /out:ScriptHook.lib
if errorlevel 1 exit /b 1
cl /nologo /std:c++20 /O2 /EHsc /W4 /LD /I "%~dp0vendor\ScriptHook" "%~dp0Scene394.cpp" ScriptHook.lib user32.lib /link /OUT:LibertyScene394.asi
exit /b %errorlevel%
