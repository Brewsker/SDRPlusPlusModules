/**
 * @file main_sdrpp_compatible.cpp
 * @brief SDR++ Compatible Noise Filter Module - Matches official SDR++ module interface
 * @author Your Name
 * @date 2025
 */

#include <memory>
#include <string>
#include <vector>
#include <complex>
#include <iostream>
#include <windows.h>
#include <map>

#include "../include/NoiseFilter.h"
#include "gui/PluginGUI.h"

// Define the module info structure that SDR++ expects
struct ModuleInfo_t {
    const char* name;
    const char* description;
    const char* author;
    int version[3];
    int maxInstances;
};

#define SDRPP_MOD_INFO extern "C" __declspec(dllexport) ModuleInfo_t _INFO_ =

// SDR++ Module Interface - exact function signatures
SDRPP_MOD_INFO{
    /* Name:            */ "noise_filter",
    /* Description:     */ "Advanced noise filtering and removal for SDR signals",
    /* Author:          */ "SDR++ Community",
    /* Version:         */ {1, 0, 0},
    /* Max instances    */ -1
};

// Simplified module class for SDR++ compatibility
class NoiseFilterInstance {
public:
    NoiseFilterInstance(std::string name) : moduleName(name), enabled(false) {
        // Initialize our noise filter
        noiseFilter = std::make_unique<NoiseFilter>();
        noiseFilter->init(48000.0);  // Default sample rate
        
        // Initialize GUI
        gui = std::make_unique<PluginGUI>(name, noiseFilter.get());
        
        std::cout << "NoiseFilter: Instance '" << name << "' created" << std::endl;
    }

    ~NoiseFilterInstance() {
        std::cout << "NoiseFilter: Instance '" << moduleName << "' destroyed" << std::endl;
    }

    void postInit() {
        // Post-initialization
    }

    void enable() {
        enabled = true;
        if (noiseFilter) {
            noiseFilter->setEnabled(true);
        }
        std::cout << "NoiseFilter: Instance '" << moduleName << "' enabled" << std::endl;
    }

    void disable() {
        enabled = false;
        if (noiseFilter) {
            noiseFilter->setEnabled(false);
        }
        std::cout << "NoiseFilter: Instance '" << moduleName << "' disabled" << std::endl;
    }

    bool isEnabled() {
        return enabled;
    }

    void start() {
        // Start processing
    }

    void stop() {
        // Stop processing
    }

    void tune(double freq) {
        // Handle frequency changes
    }

    void menuHandler() {
        if (gui && enabled) {
            gui->draw();
            
            // Apply any setting changes
            if (gui->hasSettingsChanged()) {
                auto filterType = static_cast<NoiseFilter::FilterType>(gui->getFilterType());
                float threshold = gui->getThreshold();
                float strength = gui->getStrength();
                
                if (noiseFilter) {
                    noiseFilter->setFilterType(filterType);
                    noiseFilter->setThreshold(threshold);
                    noiseFilter->setStrength(strength);
                }
            }
        }
    }

private:
    std::string moduleName;
    bool enabled;
    std::unique_ptr<NoiseFilter> noiseFilter;
    std::unique_ptr<PluginGUI> gui;
};

// Global storage for instances (simplified)
static std::map<std::string, std::unique_ptr<NoiseFilterInstance>> instances;

// SDR++ Module Interface Functions - EXACT signatures expected by SDR++
extern "C" {

#ifdef _WIN32
#define MOD_EXPORT __declspec(dllexport)
#else
#define MOD_EXPORT __attribute__((visibility("default")))
#endif

MOD_EXPORT void _INIT_() {
    // Module initialization
    std::cout << "NoiseFilter: Module _INIT_ called" << std::endl;
}

MOD_EXPORT void* _CREATE_INSTANCE_(std::string name) {
    std::cout << "NoiseFilter: Creating instance '" << name << "'" << std::endl;
    try {
        auto instance = std::make_unique<NoiseFilterInstance>(name);
        auto ptr = instance.get();
        instances[name] = std::move(instance);
        return ptr;
    }
    catch (const std::exception& e) {
        std::cout << "NoiseFilter: Failed to create instance: " << e.what() << std::endl;
        return nullptr;
    }
}

MOD_EXPORT void _DELETE_INSTANCE_(void* instance) {
    std::cout << "NoiseFilter: Deleting instance" << std::endl;
    // Find and remove the instance
    for (auto it = instances.begin(); it != instances.end(); ++it) {
        if (it->second.get() == instance) {
            instances.erase(it);
            break;
        }
    }
}

MOD_EXPORT void _END_() {
    std::cout << "NoiseFilter: Module _END_ called" << std::endl;
    instances.clear();
}

// DLL entry point
BOOL APIENTRY DllMain(HMODULE hModule, DWORD ul_reason_for_call, LPVOID lpReserved) {
    switch (ul_reason_for_call) {
    case DLL_PROCESS_ATTACH:
        std::cout << "NoiseFilter: DLL attached" << std::endl;
        break;
    case DLL_PROCESS_DETACH:
        std::cout << "NoiseFilter: DLL detached" << std::endl;
        break;
    }
    return TRUE;
}

} // extern "C"
