@echo off
REM Fix SDR++ Config for Noise Filter Module

echo ================================================
echo SDR++ Configuration Fix for Noise Filter Module
echo ================================================
echo.

set "SDRPP_DIR=C:\Users\brook\OneDrive\Documents\Projects\SDRPlusPlus\sdrpp_windows_x64\"
set "CONFIG_FILE=%SDRPP_DIR%config.json"

echo Checking if SDR++ is running...
tasklist /FI "IMAGENAME eq sdrpp.exe" 2>NUL | find /I /N "sdrpp.exe">NUL
if "%ERRORLEVEL%"=="0" (
    echo ❌ SDR++ is currently running!
    echo Please close SDR++ completely before updating configuration.
    echo.
    echo Steps:
    echo 1. Close SDR++ completely
    echo 2. Run this script again
    echo 3. Restart SDR++
    echo.
    pause
    exit /b 1
)

echo ✅ SDR++ is not running - safe to update config

echo.
echo Creating backup of config.json...
copy "%CONFIG_FILE%" "%CONFIG_FILE%.backup" >nul
if %errorLevel% EQU 0 (
    echo ✅ Backup created: %CONFIG_FILE%.backup
) else (
    echo ❌ Failed to create backup - check permissions
    pause
    exit /b 1
)

echo.
echo Current modules configuration:
findstr /C:"modules" "%CONFIG_FILE%"

echo.
echo Updating configuration to include noise filter module...

REM Use PowerShell to properly update JSON
powershell -Command ^
"$config = Get-Content '%CONFIG_FILE%' | ConvertFrom-Json; ^
if ($config.modules -eq $null) { $config.modules = @() }; ^
if ($config.modules -notcontains './modules/noise_filter_simple_dll.dll') { ^
    $config.modules += './modules/noise_filter_simple_dll.dll'; ^
    Write-Host 'Added noise filter module to configuration'; ^
} else { ^
    Write-Host 'Module already in configuration'; ^
}; ^
$config | ConvertTo-Json -Depth 10 | Set-Content '%CONFIG_FILE%'"

if %errorLevel% EQU 0 (
    echo ✅ Configuration updated successfully
) else (
    echo ❌ Failed to update configuration
    echo Restoring backup...
    copy "%CONFIG_FILE%.backup" "%CONFIG_FILE%" >nul
    pause
    exit /b 1
)

echo.
echo Verifying updated configuration:
findstr /C:"noise_filter" "%CONFIG_FILE%"

if %errorLevel% EQU 0 (
    echo ✅ Module found in updated configuration
) else (
    echo ❌ Module not found - manual edit may be required
)

echo.
echo ================================================
echo CONFIGURATION UPDATE COMPLETE
echo ================================================
echo.
echo ✅ Module file: %SDRPP_DIR%modules\noise_filter_simple_dll.dll
echo ✅ Config updated: %CONFIG_FILE%
echo ✅ Backup saved: %CONFIG_FILE%.backup
echo.
echo NEXT STEPS:
echo 1. Start SDR++
echo 2. Look for "Module Manager" in the menu
echo 3. Find "noise_filter_simple_dll" in the list
echo 4. Enable the module if it's disabled
echo 5. Look for "Noise Filter" in the main menu
echo.
echo If you still don't see the module:
echo - Check the Module Manager first
echo - Look for any error messages in SDR++ console
echo - Verify the module is enabled in Module Manager
echo.

pause
