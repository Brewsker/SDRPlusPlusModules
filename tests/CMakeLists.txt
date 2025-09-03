cmake_minimum_required(VERSION 3.13)
project(noise_filter_tests)

# Find testing framework (using Catch2 as example)
find_package(Catch2 QUIET)

if(Catch2_FOUND)
    # Enable testing
    enable_testing()
    
    # Test source files
    set(TEST_SOURCES
        test_noise_filter.cpp
        # Add more test files here
    )
    
    # Create test executable
    add_executable(${PROJECT_NAME} ${TEST_SOURCES})
    
    # Link libraries
    target_link_libraries(${PROJECT_NAME} PRIVATE
        Catch2::Catch2WithMain
        fftw3f
        # Link against the noise filter library when available
        # noise_filter
    )
    
    # Include directories
    target_include_directories(${PROJECT_NAME} PRIVATE
        "../NoiseFilterPlugin/include"
        "../NoiseFilterPlugin/src"
    )
    
    # Add tests to CTest
    include(CTest)
    include(Catch)
    catch_discover_tests(${PROJECT_NAME})
    
    message(STATUS "Tests enabled - Catch2 found")
else()
    message(STATUS "Tests disabled - Catch2 not found")
    
    # Create a dummy target for compatibility
    add_custom_target(${PROJECT_NAME}
        COMMAND ${CMAKE_COMMAND} -E echo "Tests not available - install Catch2 to enable testing"
    )
endif()
