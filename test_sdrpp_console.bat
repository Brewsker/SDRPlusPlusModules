@echo off
echo Starting SDR++ with console output...
echo Look for "NoiseFilter:" messages to see if module loads
echo.
cd /d "C:\Users\brook\OneDrive\Documents\Projects\SDRPlusPlus\sdrpp_windows_x64"
echo Current directory: %CD%
echo.
echo Config modules:
type config.json | findstr /C:"modules"
echo.
echo Available module files:
dir modules\noise_filter*.dll
echo.
echo Starting SDR++ now (press Ctrl+C to exit)...
sdrpp.exe
