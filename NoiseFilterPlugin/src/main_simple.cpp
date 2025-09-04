/**
 * @file main.cpp
 * @brief Minimal SDR++ Noise Filter Plugin - Main entry point (without external dependencies)
 * @author Your Name
 * @date 2025
 */

#include <string>
#include <memory>
#include "../include/NoiseFilter.h"
#include "gui/PluginGUI.h"

// Simple placeholder module class for compilation test
class NoiseFilterModule {
public:
    NoiseFilterModule(const std::string& name) : moduleName(name) {
        // Initialize noise filter
        noiseFilter = std::make_unique<NoiseFilter>();
        noiseFilter->setSampleRate(48000.0); // Default sample rate
        
        // Initialize GUI
        gui = std::make_unique<PluginGUI>(name, noiseFilter.get());
    }
    
    ~NoiseFilterModule() {
        // Cleanup will be handled by unique_ptr destructors
    }
    
    void postInit() {
        // Post-initialization tasks
    }
    
    void enable() {
        enabled = true;
        if (noiseFilter) {
            noiseFilter->setEnabled(true);
        }
    }
    
    void disable() {
        enabled = false;
        if (noiseFilter) {
            noiseFilter->setEnabled(false);
        }
    }
    
    bool isEnabled() const {
        return enabled;
    }
    
    void menuHandler() {
        if (gui && enabled) {
            gui->draw();
        }
    }
    
private:
    std::string moduleName;
    std::unique_ptr<NoiseFilter> noiseFilter;
    std::unique_ptr<PluginGUI> gui;
    bool enabled = false;
};

// Global module instance
std::unique_ptr<NoiseFilterModule> instance;

// Module export functions (simplified for compilation test)
extern "C" {
    // Module creation function
    __declspec(dllexport) void _CREATE_(const char* name) {
        instance = std::make_unique<NoiseFilterModule>(std::string(name));
        instance->postInit();
    }
    
    // Module deletion function
    __declspec(dllexport) void _DELETE_() {
        instance.reset();
    }
    
    // Enable function
    __declspec(dllexport) void _ENABLE_() {
        if (instance) {
            instance->enable();
        }
    }
    
    // Disable function
    __declspec(dllexport) void _DISABLE_() {
        if (instance) {
            instance->disable();
        }
    }
    
    // Menu handler function
    __declspec(dllexport) void _MENU_() {
        if (instance) {
            instance->menuHandler();
        }
    }
}
