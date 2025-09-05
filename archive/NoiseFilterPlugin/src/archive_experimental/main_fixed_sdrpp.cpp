/**
 * @file main_fixed_sdrpp.cpp
 * @brief Fixed SDR++ Module - Proper implementation with error handling
 */

#include <memory>
#include <string>
#include <iostream>

#include "../include/NoiseFilter.h"
#include "gui/PluginGUI.h"

// Module info structure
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

// Instance class with proper error handling
class NoiseFilterInstance {
public:
    NoiseFilterInstance(const std::string& name) : instanceName(name), enabled(false) {
        try {
            filter = std::make_unique<NoiseFilter>();
            filter->init(48000.0);
            gui = std::make_unique<PluginGUI>(name, filter.get());
            initialized = true;
            std::cout << "NoiseFilter: Successfully created instance " << name << std::endl;
        } catch (const std::exception& e) {
            std::cout << "NoiseFilter: Error creating instance " << name << ": " << e.what() << std::endl;
            initialized = false;
        } catch (...) {
            std::cout << "NoiseFilter: Unknown error creating instance " << name << std::endl;
            initialized = false;
        }
    }
    
    ~NoiseFilterInstance() {
        try {
            if (filter) filter->setEnabled(false);
            gui.reset();
            filter.reset();
            std::cout << "NoiseFilter: Destroyed instance " << instanceName << std::endl;
        } catch (...) {
            // Ignore exceptions in destructor
        }
    }
    
    bool isInitialized() const { return initialized; }
    
    void enable() { 
        if (initialized && filter) {
            enabled = true; 
            filter->setEnabled(true); 
        }
    }
    
    void disable() { 
        if (initialized && filter) {
            enabled = false; 
            filter->setEnabled(false); 
        }
    }
    
    bool isEnabled() const { return enabled && initialized; }
    
    void menuHandler() {
        if (initialized && gui) {
            try {
                gui->draw();
            } catch (...) {
                // Ignore GUI errors
            }
        }
    }
    
private:
    std::string instanceName;
    bool enabled;
    bool initialized;
    std::unique_ptr<NoiseFilter> filter;
    std::unique_ptr<PluginGUI> gui;
};

// Global instance storage with smart pointer
static std::unique_ptr<NoiseFilterInstance> globalInstance;

// Safe module exports with proper error handling
__declspec(dllexport) ModuleInfo_t* _INFO_() {
    return &moduleInfo;
}

__declspec(dllexport) void _INIT_() {
    try {
        std::cout << "NoiseFilter: Module initialized" << std::endl;
    } catch (...) {
        // Minimal initialization - just return safely
    }
}

__declspec(dllexport) void* _CREATE_INSTANCE_(const char* name) {
    try {
        std::string safeName = name ? std::string(name) : "default";
        std::cout << "NoiseFilter: Creating instance: " << safeName << std::endl;
        
        globalInstance = std::make_unique<NoiseFilterInstance>(safeName);
        
        if (globalInstance && globalInstance->isInitialized()) {
            return globalInstance.get();
        } else {
            std::cout << "NoiseFilter: Instance creation failed" << std::endl;
            globalInstance.reset();
            return nullptr;
        }
    } catch (const std::exception& e) {
        std::cout << "NoiseFilter: Exception in _CREATE_INSTANCE_: " << e.what() << std::endl;
        globalInstance.reset();
        return nullptr;
    } catch (...) {
        std::cout << "NoiseFilter: Unknown exception in _CREATE_INSTANCE_" << std::endl;
        globalInstance.reset();
        return nullptr;
    }
}

__declspec(dllexport) void _DELETE_INSTANCE_(void* instance) {
    try {
        std::cout << "NoiseFilter: Deleting instance" << std::endl;
        globalInstance.reset();
    } catch (...) {
        // Safe cleanup - ignore exceptions
        globalInstance.reset();
    }
}

__declspec(dllexport) void _END_() {
    try {
        std::cout << "NoiseFilter: Module shutdown" << std::endl;
        globalInstance.reset();
    } catch (...) {
        // Safe shutdown - ignore exceptions
    }
}

} // extern "C"
