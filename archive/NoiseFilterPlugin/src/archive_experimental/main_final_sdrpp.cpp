/**
 * @file main_final_sdrpp.cpp
 * @brief Final SDR++ Module - Minimal working implementation
 * @author Your Name
 * @date 2025
 */

#include <memory>
#include <string>
#include <iostream>

#include "../include/NoiseFilter.h"
#include "gui/PluginGUI.h"

// Module info structure
struct ModuleInfo {
    const char* name = "noise_filter";
    const char* description = "Noise filtering module for SDR++";
    const char* author = "Community";
    int version[3] = {1, 0, 0};
    int maxInstances = -1;
};

static ModuleInfo moduleInfo;

// Simple instance class
class SimpleInstance {
public:
    SimpleInstance(std::string name) : instanceName(name) {
        filter = std::make_unique<NoiseFilter>();
        filter->init(48000.0);
        gui = std::make_unique<PluginGUI>(name, filter.get());
        std::cout << "NoiseFilter: Created instance " << name << std::endl;
    }
    
    ~SimpleInstance() {
        std::cout << "NoiseFilter: Destroyed instance " << instanceName << std::endl;
    }
    
    void enable() { enabled = true; filter->setEnabled(true); }
    void disable() { enabled = false; filter->setEnabled(false); }
    bool isEnabled() { return enabled; }
    
    void menuHandler() {
        if (gui) gui->draw();
    }
    
private:
    std::string instanceName;
    bool enabled = false;
    std::unique_ptr<NoiseFilter> filter;
    std::unique_ptr<PluginGUI> gui;
};

// Global instance storage
static std::unique_ptr<SimpleInstance> globalInstance;

// Required SDR++ exports
extern "C" {

__declspec(dllexport) void* _INFO_() {
    return &moduleInfo;
}

__declspec(dllexport) void _INIT_() {
    std::cout << "NoiseFilter: _INIT_ called" << std::endl;
}

__declspec(dllexport) void* _CREATE_INSTANCE_(std::string name) {
    std::cout << "NoiseFilter: _CREATE_INSTANCE_ called with name: " << name << std::endl;
    try {
        globalInstance = std::make_unique<SimpleInstance>(name);
        return globalInstance.get();
    } catch (...) {
        std::cout << "NoiseFilter: Failed to create instance" << std::endl;
        return nullptr;
    }
}

__declspec(dllexport) void _DELETE_INSTANCE_(void* instance) {
    std::cout << "NoiseFilter: _DELETE_INSTANCE_ called" << std::endl;
    globalInstance.reset();
}

__declspec(dllexport) void _END_() {
    std::cout << "NoiseFilter: _END_ called" << std::endl;
    globalInstance.reset();
}

} // extern "C"
