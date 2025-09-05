cmake_minimum_required(VERSION 3.13)
project(sdrModules VERSION 1.0.0)

# Set C++ standard
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Set build type
if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Release)
endif()

# SDR++ paths
set(SDRPP_SOURCE_DIR "C:/Users/brook/OneDrive/Documents/Projects/SDRPlusPlus-Source")
set(SDRPP_INSTALL_DIR "C:/Users/brook/OneDrive/Documents/Projects/SDRPlusPlus/sdrpp_windows_x64")

# Add SDR++ include directories
include_directories(${SDRPP_SOURCE_DIR}/core/src)
include_directories(${SDRPP_SOURCE_DIR}/decoder_modules)
include_directories(${SDRPP_SOURCE_DIR}/misc_modules)
include_directories(${SDRPP_SOURCE_DIR}/radio)
include_directories(${SDRPP_SOURCE_DIR}/sink_modules)
include_directories(${SDRPP_SOURCE_DIR}/source_modules)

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

# Link directories
link_directories(${SDRPP_INSTALL_DIR})

# For now, comment out external dependencies until we have a working base
# find_package(PkgConfig REQUIRED)
# find_package(fftw3f REQUIRED)

# Add subdirectories
add_subdirectory(NoiseFilterPlugin)
add_subdirectory(tests)

# Set output directories
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin")
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/lib")
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/lib")

# Enhanced SDR++ Module with complete DSP functionality
add_library(noise_filter_enhanced SHARED
    NoiseFilterPlugin/src/main_enhanced_sdrpp.cpp
)

target_compile_definitions(noise_filter_enhanced PRIVATE
    WIN32_LEAN_AND_MEAN
    NOMINMAX
)

target_compile_features(noise_filter_enhanced PRIVATE cxx_std_17)
