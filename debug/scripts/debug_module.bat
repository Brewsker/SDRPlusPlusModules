@echo off
echo ========================================
echo SDR++ Module Debug Monitor
echo ========================================
echo.

echo Checking module status...
cd /d "%~dp0\.."

:: Check if our module exists
if exist "..\..\SDRPlusPlus\sdrpp_windows_x64\modules\hello_world.dll" (
    echo [OK] hello_world.dll found in modules directory
) else (
    echo [ERROR] hello_world.dll NOT found in modules directory
    goto :end
)

:: Check file size and timestamp
for %%F in ("..\..\SDRPlusPlus\sdrpp_windows_x64\modules\hello_world.dll") do (
    echo [INFO] Module size: %%~zF bytes
    echo [INFO] Last modified: %%~tF
)

echo.
echo Starting SDR++ with debug monitoring...
echo [INFO] Debug console will appear if module loads
echo [INFO] Check debug/logs/ for detailed logs
echo [INFO] Press Ctrl+C to stop monitoring
echo.

:: Start SDR++ and capture output
cd "..\..\SDRPlusPlus\sdrpp_windows_x64"
echo [START] Launching SDR++...
.\sdrpp.exe 2>&1

:end
echo.
echo Debug session ended.
pause
