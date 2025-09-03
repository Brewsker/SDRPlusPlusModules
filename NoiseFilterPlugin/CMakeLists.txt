cmake_minimum_required(VERSION 3.13)
project(noise_filter_plugin)

# Set module name
set(MODULE_NAME "noise_filter")

# Source files
file(GLOB_RECURSE SRC "src/*.cpp")

# Create the module
add_library(${MODULE_NAME} SHARED ${SRC})

# Include directories
target_include_directories(${MODULE_NAME} PRIVATE
    "include/"
    "src/"
    # Add SDR++ include paths here
    # "${SDRPP_CORE_ROOT}/src"
)

# Link libraries
target_link_libraries(${MODULE_NAME} PRIVATE
    fftw3f
    # Add SDR++ core library here
    # sdrpp_core
)

# Platform-specific settings
if(MSVC)
    # Windows DLL export
    target_compile_definitions(${MODULE_NAME} PRIVATE "_CRT_SECURE_NO_WARNINGS")
    target_compile_definitions(${MODULE_NAME} PRIVATE "NOMINMAX")
    set_target_properties(${MODULE_NAME} PROPERTIES PREFIX "")
    set_target_properties(${MODULE_NAME} PROPERTIES SUFFIX ".dll")
else()
    # Linux SO
    set_target_properties(${MODULE_NAME} PROPERTIES PREFIX "")
    set_target_properties(${MODULE_NAME} PROPERTIES SUFFIX ".so")
endif()

# Set output directory
set_target_properties(${MODULE_NAME} PROPERTIES
    LIBRARY_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/modules"
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/modules"
)
