@echo off
REM SDR++ Noise Filter Module - Integration Readiness Check
REM This script validates that everything is ready for SDR++ integration

echo ============================================
echo SDR++ Noise Filter - Integration Readiness
echo ============================================
echo.

set "ERRORS=0"
set "WARNINGS=0"

echo Checking build artifacts...
echo.

REM Check if module DLL exists
set "MODULE_DLL=build\modules\Release\noise_filter_simple_dll.dll"
if exist "%MODULE_DLL%" (
    echo ✅ Module DLL found: %MODULE_DLL%
    
    REM Get file size
    for %%A in ("%MODULE_DLL%") do set "DLL_SIZE=%%~zA"
    echo    Size: %DLL_SIZE% bytes
    
    REM Check if it's too small (likely build error)
    if %DLL_SIZE% LSS 50000 (
        echo ⚠️  WARNING: DLL size seems small, may indicate build issues
        set /a WARNINGS+=1
    )
) else (
    echo ❌ ERROR: Module DLL not found at %MODULE_DLL%
    echo    Please build the module first: cmake --build . --config Release
    set /a ERRORS+=1
)

REM Check if test executable exists
set "TEST_EXE=build\bin\Release\test_sdrpp_integration.exe"
if exist "%TEST_EXE%" (
    echo ✅ Integration test found: %TEST_EXE%
) else (
    echo ❌ ERROR: Integration test not found at %TEST_EXE%
    echo    Please build: cmake --build . --config Release --target test_sdrpp_integration
    set /a ERRORS+=1
)

REM Check if comprehensive test exists  
set "COMP_TEST=build\bin\Release\noise_filter_comprehensive_test.exe"
if exist "%COMP_TEST%" (
    echo ✅ Comprehensive test found: %COMP_TEST%
) else (
    echo ⚠️  WARNING: Comprehensive test not found at %COMP_TEST%
    set /a WARNINGS+=1
)

echo.
echo Checking documentation...

REM Check for integration guide
if exist "docs\SDR++_Integration_Guide.md" (
    echo ✅ Integration guide found
) else (
    echo ❌ ERROR: Integration guide missing
    set /a ERRORS+=1
)

REM Check for integration README
if exist "INTEGRATION_README.md" (
    echo ✅ Integration README found
) else (
    echo ⚠️  WARNING: Integration README missing
    set /a WARNINGS+=1
)

echo.
echo Testing module functionality...

REM Test the module if possible
if exist "%TEST_EXE%" (
    echo Running integration test...
    pushd build\bin\Release
    test_sdrpp_integration.exe > test_output.txt 2>&1
    set "TEST_RESULT=%ERRORLEVEL%"
    popd
    
    if %TEST_RESULT% EQU 0 (
        echo ✅ Integration test PASSED
    ) else (
        echo ❌ ERROR: Integration test FAILED
        echo    Check build\bin\Release\test_output.txt for details
        set /a ERRORS+=1
    )
) else (
    echo ⚠️  Skipping functionality test (executable not found)
    set /a WARNINGS+=1
)

echo.
echo Checking integration tools...

REM Check installer script
if exist "install_sdrpp_module.bat" (
    echo ✅ Installation script found
) else (
    echo ⚠️  WARNING: Installation script missing
    set /a WARNINGS+=1
)

REM Check for CMake build files
if exist "build\CMakeCache.txt" (
    echo ✅ CMake build configured
) else (
    echo ⚠️  WARNING: CMake not configured, run: cmake -B build -S .
    set /a WARNINGS+=1
)

echo.
echo ============================================
echo Integration Readiness Summary
echo ============================================

if %ERRORS% EQU 0 (
    if %WARNINGS% EQU 0 (
        echo 🎉 READY FOR INTEGRATION!
        echo ✅ All checks passed
        echo ✅ Module is fully functional
        echo ✅ Documentation complete
        echo ✅ Integration tools available
        echo.
        echo Next steps:
        echo 1. Run install_sdrpp_module.bat
        echo 2. Start SDR++ and enable the module
        echo 3. Access via "Noise Filter" menu
    ) else (
        echo ⚠️  READY WITH WARNINGS
        echo ✅ Core functionality working
        echo ⚠️  %WARNINGS% warning(s) found
        echo.
        echo The module is functional but some optional components are missing.
        echo Integration should work, but consider addressing warnings.
    )
) else (
    echo ❌ NOT READY FOR INTEGRATION
    echo ❌ %ERRORS% error(s) found
    if %WARNINGS% GTR 0 (
        echo ⚠️  %WARNINGS% warning(s) found
    )
    echo.
    echo Please fix the errors above before attempting integration.
)

echo.
echo Detailed integration instructions: docs\SDR++_Integration_Guide.md
echo Quick start guide: INTEGRATION_README.md
echo.

if %ERRORS% EQU 0 (
    echo Ready to integrate with SDR++! 🚀
) else (
    echo Fix errors and run this check again.
)

echo.
pause
