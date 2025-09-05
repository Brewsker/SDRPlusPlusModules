cmake_minimum_required(VERSION 3.13)
project(sdrModules VERSION 1.0.0)

# ============================================================================
# STERILIZED ROOT CONFIGURATION
# ============================================================================

# Set C++ standard
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Set build type
if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Release)
endif()

# Platform-specific settings
if(MSVC)
    set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} /O2 /Ob2 /std:c++17 /EHsc")
    set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} /wd4250 /wd4244")
    add_definitions(-D_USE_MATH_DEFINES)
    add_definitions(-DNOMINMAX)
    add_definitions(-D_WIN32_WINNT=0x0601)
else()
    set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -O3 -std=c++17 -Wno-unused-command-line-argument")
endif()

# Set output directories
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin")
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/lib")
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/lib")

# Add subdirectories - ESSENTIAL ONLY
add_subdirectory(NoiseFilterPlugin)

# Tests are optional
if(BUILD_TESTS)
    add_subdirectory(tests)
endif()

message(STATUS "🧹 STERILIZED BUILD: Essential noise filter module only")
message(STATUS "📦 BUILD TARGET: noise_filter_correct.dll")
