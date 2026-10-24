@echo off
setlocal
set PYTHONDONTWRITEBYTECODE=1
set LS_BACKGROUND_LOCAL278=1
where cl >nul 2>&1
if errorlevel 1 exit /b 1
cmake -S "%~dp0source" -B "%~dp0build" -G Ninja -DCMAKE_BUILD_TYPE=Release %*
if errorlevel 1 exit /b %errorlevel%
cmake --build "%~dp0build" --target OnyxOak.ExtraNightShadows --parallel 2
if errorlevel 1 exit /b %errorlevel%
python -B "%~dp0shader-source\headlight-filter\BuildReceiver.py"
exit /b %errorlevel%
