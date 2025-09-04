@echo off
echo ====================================================
echo SDR++ Module Debug Diagnostic Tool
echo ====================================================

echo.
echo 1. Checking SDR++ installation...
set SDR_PATH="C:\Users\brook\OneDrive\Documents\Projects\SDRPlusPlus\sdrpp_windows_x64"
if exist %SDR_PATH%\sdrpp.exe (
    echo ✓ SDR++ found at %SDR_PATH%
) else (
    echo ✗ SDR++ not found at %SDR_PATH%
    exit /b 1
)

echo.
echo 2. Checking module files...
dir %SDR_PATH%\modules\noise_filter*.dll

echo.
echo 3. Checking DLL exports...
echo Checking noise_filter_final.dll exports:
powershell -Command "& { $dllPath = '%SDR_PATH%\modules\noise_filter_final.dll'; if (Test-Path $dllPath) { Write-Host 'DLL exists, size:' (Get-Item $dllPath).Length 'bytes' } else { Write-Host 'DLL not found' } }"

echo.
echo 4. Checking config.json modules section...
powershell -Command "& { $config = Get-Content '%SDR_PATH%\config.json' | ConvertFrom-Json; Write-Host 'Modules in config:'; $config.modules | ForEach-Object { Write-Host '  -' $_ } }"

echo.
echo 5. Starting SDR++ with verbose logging...
echo Press Ctrl+C to stop SDR++ and view output
echo Look for module loading messages in the console...
cd /d %SDR_PATH%
echo Starting SDR++ now...
timeout /t 3
sdrpp.exe --console
