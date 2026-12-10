@echo off
"%~dp0support\Collect-Support.exe" --game "%~dp0."
if errorlevel 1 echo Support collection failed. Read the message above; game files were not changed.
pause
