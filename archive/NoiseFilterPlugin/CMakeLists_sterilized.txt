cmake_minimum_required(VERSION 3.13)
project(noise_filter)

# ============================================================================
# STERILIZED - Essential Files Only (Post-Cleanup)
# ============================================================================

# Essential source files for the working module
set(CORE_DSP_FILES
    "${CMAKE_CURRENT_SOURCE_DIR}/src/NoiseFilter.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/filter/NoiseFilter.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/gui/PluginGUI.cpp"
)

# Include directories
include_directories("include")
include_directories("src")

# SDR++ source directory
set(SDRPP_SOURCE_DIR "C:/Users/brook/OneDrive/Documents/Projects/SDRPlusPlus-Source")

# Check if SDR++ source is available
if(EXISTS ${SDRPP_SOURCE_DIR})
    message(STATUS "Found SDR++ source at: ${SDRPP_SOURCE_DIR}")
    
    # Add SDR++ include directories
    include_directories("${SDRPP_SOURCE_DIR}/core/src")
    include_directories("${SDRPP_SOURCE_DIR}/core/src/imgui")
    
    # Add preprocessor definition to indicate SDR++ headers are available
    add_definitions(-DSDRPP_HEADERS_AVAILABLE)
    
    set(SDRPP_AVAILABLE TRUE)
else()
    message(WARNING "SDR++ source not found - building in standalone mode")
    set(SDRPP_AVAILABLE FALSE)
endif()

# ============================================================================
# Core Tests (Keep for validation)
# ============================================================================

# Comprehensive test executable
add_executable(noise_filter_comprehensive_test 
    "${CMAKE_CURRENT_SOURCE_DIR}/src/NoiseFilter.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/comprehensive_test.cpp"
)

# Platform-specific settings
if(MSVC)
    target_compile_definitions(noise_filter_comprehensive_test PRIVATE -D_WIN32_WINNT=0x0601)
    target_compile_definitions(noise_filter_comprehensive_test PRIVATE -DNOMINMAX)
    target_compile_definitions(noise_filter_comprehensive_test PRIVATE -D_USE_MATH_DEFINES)
endif()

set_target_properties(noise_filter_comprehensive_test PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin"
)

# ============================================================================
# WORKING SDR++ MODULE (The only one that matters)
# ============================================================================

# The WORKING module - noise_filter_correct
add_library(noise_filter_correct SHARED
    "${CMAKE_CURRENT_SOURCE_DIR}/src/main_correct_sdrpp.cpp"
)

set_target_properties(noise_filter_correct PROPERTIES
    OUTPUT_NAME "noise_filter_correct"
    LIBRARY_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/modules"
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/modules"
)

if(MSVC)
    set_target_properties(noise_filter_correct PROPERTIES
        WINDOWS_EXPORT_ALL_SYMBOLS TRUE
        SUFFIX ".dll"
    )
endif()

message(STATUS "✅ STERILIZED: Essential SDR++ module 'noise_filter_correct' configured")

# ============================================================================
# Integration Test (Keep for debugging)
# ============================================================================

add_executable(test_sdrpp_integration
    "${CMAKE_CURRENT_SOURCE_DIR}/src/test_sdrpp_integration.cpp"
)

set_target_properties(test_sdrpp_integration PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin"
)

message(STATUS "🧹 CLEANUP COMPLETE: Archived ${ARCHIVE_COUNT} experimental files")
message(STATUS "📦 ESSENTIAL FILES: main_correct_sdrpp.cpp + core DSP + tests only")
