cmake_minimum_required(VERSION 3.13)
project(noise_filter)

# Collect source files for traditional noise reduction
set(SRC 
    "${CMAKE_CURRENT_SOURCE_DIR}/src/filter/NoiseFilter.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/gui/PluginGUI.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/main_sdrpp_simple.cpp"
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

# Create executable for testing (DLL/SO for final SDR++ integration)
add_executable(noise_filter_test ${SRC})

# Create comprehensive test executable
add_executable(noise_filter_comprehensive_test 
    "${CMAKE_CURRENT_SOURCE_DIR}/src/filter/NoiseFilter.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/gui/PluginGUI.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/comprehensive_test.cpp"
)

# Set output name and properties
set_target_properties(noise_filter_test PROPERTIES OUTPUT_NAME "noise_filter_test")
set_target_properties(noise_filter_comprehensive_test PROPERTIES OUTPUT_NAME "noise_filter_comprehensive_test")

# Platform-specific settings
if(MSVC)
    target_compile_definitions(noise_filter_test PRIVATE -D_WIN32_WINNT=0x0601)
    target_compile_definitions(noise_filter_test PRIVATE -DNOMINMAX)
    target_compile_definitions(noise_filter_test PRIVATE -D_USE_MATH_DEFINES)
    
    target_compile_definitions(noise_filter_comprehensive_test PRIVATE -D_WIN32_WINNT=0x0601)
    target_compile_definitions(noise_filter_comprehensive_test PRIVATE -DNOMINMAX)
    target_compile_definitions(noise_filter_comprehensive_test PRIVATE -D_USE_MATH_DEFINES)
endif()

# Find sdrpp_core library
if(SDRPP_AVAILABLE)
    find_library(SDRPP_CORE_LIB 
        NAMES sdrpp_core
        PATHS 
            "${SDRPP_SOURCE_DIR}/build/Release"
            "${SDRPP_SOURCE_DIR}/build/Debug"
            "${SDRPP_SOURCE_DIR}/build"
            "C:/Users/brook/OneDrive/Documents/Projects/SDRPlusPlus/sdrpp_windows_x64"
        NO_DEFAULT_PATH
    )
    
    if(SDRPP_CORE_LIB)
        message(STATUS "Found sdrpp_core library: ${SDRPP_CORE_LIB}")
        target_link_libraries(noise_filter_test ${SDRPP_CORE_LIB})
    else()
        message(WARNING "sdrpp_core library not found - building without SDR++ linking")
    endif()
else()
    message(WARNING "Building without SDR++ integration")
endif()

# Set output directory
set_target_properties(noise_filter_test PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin"
)

set_target_properties(noise_filter_comprehensive_test PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin"
)

# ============================================================================
# SDR++ Module Target (DLL for integration with SDR++)
# ============================================================================

if(SDRPP_AVAILABLE)
    # Create SDR++ compatible module
    add_library(noise_filter_sdrpp SHARED
        src/main_sdrpp_compatible.cpp
        src/filter/NoiseFilter.cpp
        src/gui/PluginGUI.cpp
    )

    # Set target properties for SDR++ compatible module
    target_include_directories(noise_filter_sdrpp PRIVATE
        include
    )

    # Add compiler definitions
    target_compile_definitions(noise_filter_sdrpp PRIVATE
        _USE_MATH_DEFINES
        BUILDING_SDRPP_MODULE
    )

    # Set output properties for module
    set_target_properties(noise_filter_sdrpp PROPERTIES
        PREFIX ""  # No lib prefix
        SUFFIX ".dll"  # Explicit DLL extension
        RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/modules"
        LIBRARY_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/modules"
    )

    # Safe SDR++ module target for testing
add_library(noise_filter_safe SHARED
    src/main_safe_sdrpp.cpp
)

target_include_directories(noise_filter_safe PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)

# Set DLL output properties
set_target_properties(noise_filter_safe PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/modules
    LIBRARY_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/modules
    ARCHIVE_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/modules
)

if(WIN32)
    set_target_properties(noise_filter_safe PROPERTIES
        RUNTIME_OUTPUT_DIRECTORY_DEBUG ${CMAKE_BINARY_DIR}/modules/Debug
        RUNTIME_OUTPUT_DIRECTORY_RELEASE ${CMAKE_BINARY_DIR}/modules/Release
        LIBRARY_OUTPUT_DIRECTORY_DEBUG ${CMAKE_BINARY_DIR}/modules/Debug  
        LIBRARY_OUTPUT_DIRECTORY_RELEASE ${CMAKE_BINARY_DIR}/modules/Release
    )
endif()

# Fixed SDR++ module target with proper error handling
add_library(noise_filter_fixed SHARED
    src/main_fixed_sdrpp.cpp
    src/filter/NoiseFilter.cpp
    src/gui/PluginGUI.cpp
)

target_include_directories(noise_filter_fixed PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)

# Set DLL output properties
set_target_properties(noise_filter_fixed PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/modules
    LIBRARY_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/modules
    ARCHIVE_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/modules
)

if(WIN32)
    set_target_properties(noise_filter_fixed PROPERTIES
        RUNTIME_OUTPUT_DIRECTORY_DEBUG ${CMAKE_BINARY_DIR}/modules/Debug
        RUNTIME_OUTPUT_DIRECTORY_RELEASE ${CMAKE_BINARY_DIR}/modules/Release
        LIBRARY_OUTPUT_DIRECTORY_DEBUG ${CMAKE_BINARY_DIR}/modules/Debug  
        LIBRARY_OUTPUT_DIRECTORY_RELEASE ${CMAKE_BINARY_DIR}/modules/Release
    )
endif()

# Ultra minimal SDR++ module for testing
add_library(ultra_minimal SHARED
    src/main_ultra_minimal.cpp
)

# Set DLL output properties
set_target_properties(ultra_minimal PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/modules
    LIBRARY_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/modules
    ARCHIVE_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/modules
)

if(WIN32)
    set_target_properties(ultra_minimal PROPERTIES
        RUNTIME_OUTPUT_DIRECTORY_DEBUG ${CMAKE_BINARY_DIR}/modules/Debug
        RUNTIME_OUTPUT_DIRECTORY_RELEASE ${CMAKE_BINARY_DIR}/modules/Release
        LIBRARY_OUTPUT_DIRECTORY_DEBUG ${CMAKE_BINARY_DIR}/modules/Debug  
        LIBRARY_OUTPUT_DIRECTORY_RELEASE ${CMAKE_BINARY_DIR}/modules/Release
    )
endif()

# Correctly implemented SDR++ module following exact interface
add_library(noise_filter_correct SHARED
    src/main_correct_sdrpp.cpp
)

# Set DLL output properties
set_target_properties(noise_filter_correct PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/modules
    LIBRARY_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/modules
    ARCHIVE_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/modules
)

if(WIN32)
    set_target_properties(noise_filter_correct PROPERTIES
        RUNTIME_OUTPUT_DIRECTORY_DEBUG ${CMAKE_BINARY_DIR}/modules/Debug
        RUNTIME_OUTPUT_DIRECTORY_RELEASE ${CMAKE_BINARY_DIR}/modules/Release
        LIBRARY_OUTPUT_DIRECTORY_DEBUG ${CMAKE_BINARY_DIR}/modules/Debug  
        LIBRARY_OUTPUT_DIRECTORY_RELEASE ${CMAKE_BINARY_DIR}/modules/Release
    )
endif()

message(STATUS "Correctly implemented SDR++ module target 'noise_filter_correct' configured")
    
    # Create minimal SDR++ module for testing
    add_library(noise_filter_final SHARED
        src/main_final_sdrpp.cpp
        src/filter/NoiseFilter.cpp
        src/gui/PluginGUI.cpp
    )

    target_include_directories(noise_filter_final PRIVATE include)
    target_compile_definitions(noise_filter_final PRIVATE _USE_MATH_DEFINES)
    set_target_properties(noise_filter_final PROPERTIES
        PREFIX ""
        SUFFIX ".dll"
        RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/modules"
        LIBRARY_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/modules"
    )
    
    # Keep the simple DLL for testing
    add_library(noise_filter_simple_dll SHARED
        src/main_simple_dll.cpp
        src/filter/NoiseFilter.cpp
        src/gui/PluginGUI.cpp
    )

    target_include_directories(noise_filter_simple_dll PRIVATE include)
    target_compile_definitions(noise_filter_simple_dll PRIVATE _USE_MATH_DEFINES BUILDING_SIMPLE_DLL)
    set_target_properties(noise_filter_simple_dll PROPERTIES
        PREFIX ""
        SUFFIX ".dll"
        RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/modules"
        LIBRARY_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/modules"
    )
    
    # Add integration test executable
    add_executable(test_sdrpp_integration
        src/test_sdrpp_integration.cpp
    )
    
    # Set output directory for integration test
    set_target_properties(test_sdrpp_integration PROPERTIES
        RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin"
    )
    
    message(STATUS "SDR++ integration test 'test_sdrpp_integration' configured")
else()
    message(STATUS "SDR++ not available - skipping module target")
endif()
