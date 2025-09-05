/**
 * @file main_safe_sdrpp.cpp
 * @brief Safe SDR++ Module - Minimal crash-proof implementation
 */

#include <iostream>
#include <string>

// Module info structure (must be exactly what SDR++ expects)
extern "C" {

struct ModuleInfo_t {
    const char* name;
    const char* description; 
    const char* author;
    int version[3];
    int maxInstances;
};

static ModuleInfo_t moduleInfo = {
    "noise_filter",
    "Noise filtering module for SDR++",
    "Community",
    {1, 0, 0},
    -1
};

// Safe minimal exports - no complex operations during loading
__declspec(dllexport) ModuleInfo_t* _INFO_() {
    return &moduleInfo;
}

__declspec(dllexport) void _INIT_() {
    // Minimal initialization - just log
    std::cout << "NoiseFilter: Module initialized safely" << std::endl;
}

__declspec(dllexport) void* _CREATE_INSTANCE_(const char* name) {
    std::cout << "NoiseFilter: Creating instance: " << (name ? name : "null") << std::endl;
    
    // Return a simple dummy pointer for now - no complex object creation
    static int dummy = 42;
    return &dummy;
}

__declspec(dllexport) void _DELETE_INSTANCE_(void* instance) {
    std::cout << "NoiseFilter: Deleting instance" << std::endl;
    // Nothing to delete for dummy pointer
}

__declspec(dllexport) void _END_() {
    std::cout << "NoiseFilter: Module shutdown" << std::endl;
}

} // extern "C"
