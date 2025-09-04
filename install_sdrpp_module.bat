@echo off
REM SDR++ Noise Filter Module Installation Script
REM Run this script as Administrator for best results

echo ========================================
echo SDR++ Noise Filter Module Installer
echo ========================================
echo.

REM Check if running as administrator
net session >nul 2>&1
if %errorLevel% == 0 (
    echo Running with administrator privileges...
) else (
    echo WARNING: Not running as administrator. Installation may fail.
    echo Right-click and select "Run as administrator" for best results.
    echo.
)

REM Set variables
set "MODULE_NAME=noise_filter_simple_dll.dll"
set "BUILD_PATH=%~dp0build\modules\Release\%MODULE_NAME%"
set "CONFIG_BACKUP_NAME=config.json.backup_%DATE:/=-%_%TIME::=-%"

echo Looking for built module...
if not exist "%BUILD_PATH%" (
    echo ERROR: Module not found at %BUILD_PATH%
    echo Please build the module first using CMake.
    echo.
    pause
    exit /b 1
)
echo Found module: %BUILD_PATH%
echo.

REM Try to find SDR++ installation
echo Searching for SDR++ installation...
set "SDRPP_PATH="

REM Check common installation paths
for %%P in (
    "C:\Program Files\SDRPlusPlus"
    "C:\Program Files (x86)\SDRPlusPlus"
    "C:\Users\%USERNAME%\AppData\Local\SDRPlusPlus"
    "C:\SDRPlusPlus"
) do (
    if exist "%%~P\sdrpp.exe" (
        set "SDRPP_PATH=%%~P"
        goto :found_sdrpp
    )
)

REM If not found, ask user
echo SDR++ installation not found automatically.
echo Please enter the path to your SDR++ installation:
set /p SDRPP_PATH="SDR++ Path: "

:found_sdrpp
if not exist "%SDRPP_PATH%\sdrpp.exe" (
    echo ERROR: SDR++ not found at "%SDRPP_PATH%"
    echo Please check the path and try again.
    pause
    exit /b 1
)

echo Found SDR++: %SDRPP_PATH%
echo.

REM Create modules directory if it doesn't exist
set "MODULES_PATH=%SDRPP_PATH%\modules"
if not exist "%MODULES_PATH%" (
    echo Creating modules directory...
    mkdir "%MODULES_PATH%"
)

REM Copy module
echo Installing noise filter module...
copy "%BUILD_PATH%" "%MODULES_PATH%\%MODULE_NAME%" >nul
if %errorLevel% neq 0 (
    echo ERROR: Failed to copy module. Check permissions.
    pause
    exit /b 1
)
echo Module copied successfully.

REM Backup and update config
set "CONFIG_PATH=%SDRPP_PATH%\config.json"
if exist "%CONFIG_PATH%" (
    echo Backing up existing config...
    copy "%CONFIG_PATH%" "%CONFIG_PATH%.backup" >nul
    
    echo Updating SDR++ configuration...
    
    REM Create a simple config update (basic version)
    echo WARNING: Config update requires manual editing.
    echo Please add the following line to your config.json modules section:
    echo     "./modules/%MODULE_NAME%"
    echo.
    echo Also add this configuration block:
    echo   "noise_filter_simple_dll": {
    echo     "filterType": 0,
    echo     "threshold": 0.1,
    echo     "strength": 0.5,
    echo     "enabled": false
    echo   }
    echo.
) else (
    echo No existing config found. SDR++ will create one on first run.
)

REM Create desktop shortcut (optional)
echo.
set /p CREATE_SHORTCUT="Create desktop shortcut for testing? (y/n): "
if /i "%CREATE_SHORTCUT%"=="y" (
    set "TEST_PATH=%~dp0build\bin\Release\test_sdrpp_integration.exe"
    if exist "%TEST_PATH%" (
        echo Creating desktop shortcut...
        powershell "$WshShell = New-Object -comObject WScript.Shell; $Shortcut = $WshShell.CreateShortcut('%USERPROFILE%\Desktop\SDR++ Noise Filter Test.lnk'); $Shortcut.TargetPath = '%TEST_PATH%'; $Shortcut.WorkingDirectory = '%~dp0build\bin\Release'; $Shortcut.Save()"
        echo Desktop shortcut created.
    )
)

echo.
echo ========================================
echo Installation Complete!
echo ========================================
echo.
echo Module installed to: %MODULES_PATH%\%MODULE_NAME%
echo Config backed up to: %CONFIG_PATH%.backup
echo.
echo Next steps:
echo 1. Edit %CONFIG_PATH% to add the module
echo 2. Start SDR++ and enable the module
echo 3. Access controls via "Noise Filter" menu
echo.
echo For detailed instructions, see:
echo   docs\SDR++_Integration_Guide.md
echo.
echo Test the installation with:
echo   test_sdrpp_integration.exe
echo.
pause
