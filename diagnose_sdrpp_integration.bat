@echo off
REM SDR++ Module Integration Diagnostic Tool
REM This script helps diagnose why the noise filter module isn't appearing

echo ================================================
echo SDR++ Noise Filter Module - Integration Diagnosis
echo ================================================
echo.

REM Step 1: Find running SDR++ process
echo Step 1: Locating SDR++ Installation...
powershell -Command "Get-Process sdrpp -ErrorAction SilentlyContinue | Select-Object -ExpandProperty Path" > temp_sdrpp_path.txt
set /p SDRPP_EXE=<temp_sdrpp_path.txt
del temp_sdrpp_path.txt

if "%SDRPP_EXE%"=="" (
    echo ❌ SDR++ is not currently running
    echo Please start SDR++ first, then run this diagnostic
    pause
    exit /b 1
)

echo ✅ Found running SDR++: %SDRPP_EXE%

REM Extract directory path
for %%F in ("%SDRPP_EXE%") do set "SDRPP_DIR=%%~dpF"
echo ✅ SDR++ Directory: %SDRPP_DIR%

echo.
echo Step 2: Checking SDR++ Directory Structure...

REM Check for modules directory
set "MODULES_DIR=%SDRPP_DIR%modules"
if exist "%MODULES_DIR%" (
    echo ✅ Modules directory found: %MODULES_DIR%
) else (
    echo ❌ Modules directory missing: %MODULES_DIR%
    echo Creating modules directory...
    mkdir "%MODULES_DIR%"
    if exist "%MODULES_DIR%" (
        echo ✅ Modules directory created successfully
    ) else (
        echo ❌ Failed to create modules directory (permission issue?)
        echo Please run as Administrator or create manually
    )
)

REM Check for config file
set "CONFIG_FILE=%SDRPP_DIR%config.json"
if exist "%CONFIG_FILE%" (
    echo ✅ Config file found: %CONFIG_FILE%
) else (
    echo ❌ Config file missing: %CONFIG_FILE%
    echo This is normal for first-time SDR++ installations
)

echo.
echo Step 3: Checking Our Module...

set "OUR_MODULE=%~dp0build\modules\Release\noise_filter_simple_dll.dll"
if exist "%OUR_MODULE%" (
    echo ✅ Our module built: %OUR_MODULE%
    
    REM Get file size for validation
    for %%A in ("%OUR_MODULE%") do set "MODULE_SIZE=%%~zA"
    echo    Size: %MODULE_SIZE% bytes
    
    if %MODULE_SIZE% LSS 30000 (
        echo ⚠️  WARNING: Module size seems small - may indicate build issues
    )
) else (
    echo ❌ Our module not found: %OUR_MODULE%
    echo Please build the module first: cmake --build . --config Release
    pause
    exit /b 1
)

echo.
echo Step 4: Installing Module...

set "TARGET_MODULE=%MODULES_DIR%\noise_filter_simple_dll.dll"
echo Copying module to SDR++ modules directory...
echo From: %OUR_MODULE%
echo To:   %TARGET_MODULE%

copy "%OUR_MODULE%" "%TARGET_MODULE%" >nul 2>&1
if %errorLevel% EQU 0 (
    echo ✅ Module copied successfully
) else (
    echo ❌ Failed to copy module (permission issue?)
    echo Try running as Administrator or copy manually
    echo.
    echo Manual copy command:
    echo copy "%OUR_MODULE%" "%TARGET_MODULE%"
    pause
    exit /b 1
)

echo.
echo Step 5: Checking Module Dependencies...

echo Testing module loading...
powershell -Command "try { Add-Type -Path '%TARGET_MODULE%' -ErrorAction Stop; Write-Host '✅ Module loads successfully' } catch { Write-Host '❌ Module load failed:' $_.Exception.Message }" 2>nul

echo.
echo Step 6: Configuration Check...

if exist "%CONFIG_FILE%" (
    echo Checking if module is in config...
    findstr /C:"noise_filter_simple_dll" "%CONFIG_FILE%" >nul 2>&1
    if %errorLevel% EQU 0 (
        echo ✅ Module found in configuration
    ) else (
        echo ⚠️  Module not found in configuration
        echo.
        echo You need to add this line to the "modules" section of config.json:
        echo     "./modules/noise_filter_simple_dll.dll"
        echo.
        echo Example modules section:
        echo [
        echo   "./modules/radio.dll",
        echo   "./modules/recorder.dll", 
        echo   "./modules/noise_filter_simple_dll.dll"
        echo ]
    )
) else (
    echo ⚠️  No config file yet - SDR++ will create one on restart
    echo The module should be automatically detected on first run
)

echo.
echo Step 7: Recommendations...

echo.
echo 📋 TROUBLESHOOTING STEPS:
echo.
echo 1. RESTART SDR++:
echo    - Close SDR++ completely
echo    - Restart SDR++ to reload modules
echo.
echo 2. CHECK MODULE MANAGER:
echo    - In SDR++, look for "Module Manager" in the menu
echo    - The module should appear as "noise_filter_simple_dll"
echo    - Enable it if it's disabled
echo.
echo 3. MANUAL CONFIG EDIT (if needed):
echo    - Close SDR++
echo    - Edit: %CONFIG_FILE%
echo    - Add "./modules/noise_filter_simple_dll.dll" to modules array
echo    - Restart SDR++
echo.
echo 4. CHECK FOR ERRORS:
echo    - Look for error messages in SDR++ console
echo    - Check Windows Event Viewer for DLL loading errors
echo.
echo 5. VERIFY MODULE LOCATION:
echo    Module should be at: %TARGET_MODULE%
echo    Config should be at: %CONFIG_FILE%

echo.
echo ================================================
echo NEXT STEPS:
echo ================================================
echo.
echo 1. Close SDR++ completely (if still running)
echo 2. Restart SDR++ 
echo 3. Look for "Module Manager" in the menu
echo 4. Check if "noise_filter_simple_dll" appears in the list
echo 5. Enable the module if it's listed but disabled
echo.
echo If the module still doesn't appear:
echo - Check SDR++ console for error messages
echo - Try manual config editing as described above
echo - Run this diagnostic again after changes
echo.

pause
