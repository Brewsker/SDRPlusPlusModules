/**
 * @file main_ultra_minimal.cpp
 * @brief Ultra-minimal SDR++ Module - Absolutely basic implementation
 */

#include <iostream>

// Ultra-minimal module info (exact format SDR++ expects)
extern "C" {

struct ModuleInfo_t {
    int maxInstances;
    const char* name;
    const char* description;
    const char* author;
    int version_major;
    int version_minor;
    int version_patch;
};

static ModuleInfo_t moduleInfo = {
    -1,                                           // maxInstances
    "ultra_minimal",                              // name  
    "Ultra minimal test module",                  // description
    "Test",                                       // author
    1,                                            // version_major
    0,                                            // version_minor
    0                                             // version_patch
};

// Basic instance structure
struct ModuleInstance {
    std::string name;
    bool enabled;
    
    ModuleInstance(const char* instanceName) : name(instanceName), enabled(false) {
        std::cout << "UltraMinimal: Instance created: " << name << std::endl;
    }
    
    ~ModuleInstance() {
        std::cout << "UltraMinimal: Instance destroyed: " << name << std::endl;
    }
};

static ModuleInstance* globalInstance = nullptr;

// SDR++ module exports
__declspec(dllexport) ModuleInfo_t* _INFO_() {
    return &moduleInfo;
}

__declspec(dllexport) void _INIT_() {
    std::cout << "UltraMinimal: _INIT_ called" << std::endl;
}

__declspec(dllexport) void* _CREATE_INSTANCE_(const char* name) {
    std::cout << "UltraMinimal: _CREATE_INSTANCE_ called: " << (name ? name : "null") << std::endl;
    
    if (globalInstance) {
        std::cout << "UltraMinimal: Instance already exists, deleting" << std::endl;
        delete globalInstance;
    }
    
    globalInstance = new ModuleInstance(name ? name : "default");
    return globalInstance;
}

__declspec(dllexport) void _DELETE_INSTANCE_(void* instance) {
    std::cout << "UltraMinimal: _DELETE_INSTANCE_ called" << std::endl;
    if (globalInstance) {
        delete globalInstance;
        globalInstance = nullptr;
    }
}

__declspec(dllexport) void _END_() {
    std::cout << "UltraMinimal: _END_ called" << std::endl;
    if (globalInstance) {
        delete globalInstance;
        globalInstance = nullptr;
    }
}

} // extern "C"
