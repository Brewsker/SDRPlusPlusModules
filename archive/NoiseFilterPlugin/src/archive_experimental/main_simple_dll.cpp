/**
 * @file main_simple_dll.cpp
 * @brief Simple DLL demonstrating SDR++ module interface pattern
 * @author Your Name
 * @date 2025
 */

#include <memory>
#include <string>
#include <vector>
#include <complex>
#include <iostream>
#include <windows.h>

#include "../include/NoiseFilter.h"
#include "gui/PluginGUI.h"

// Module information structure
struct ModuleInfo {
    const char* name;
    const char* description;
    const char* author;
    int version[3];
    int maxInstances;
};

// Export the module info
extern "C" __declspec(dllexport) ModuleInfo moduleInfo = {
    "noise_filter",
    "Traditional noise filtering and reduction module for SDR++",
    "SDR++ Community",
    {1, 0, 0},
    -1  // Unlimited instances
};

// Simple module class that can be extended with real SDR++ integration later
class NoiseFilterModule {
public:
    NoiseFilterModule(const std::string& name) : moduleName(name), enabled(false) {
        // Initialize our proven noise filter
        noiseFilter = std::make_unique<NoiseFilter>();
        noiseFilter->init(48000.0);  // Default sample rate
        
        // Initialize GUI
        gui = std::make_unique<PluginGUI>(name, noiseFilter.get());
        
        // Log creation
        std::cout << "NoiseFilter: Module '" << name << "' created successfully" << std::endl;
    }

    ~NoiseFilterModule() {
        std::cout << "NoiseFilter: Module '" << moduleName << "' destroyed" << std::endl;
    }

    void enable() {
        enabled = true;
        if (noiseFilter) {
            noiseFilter->setEnabled(true);
        }
        std::cout << "NoiseFilter: Module '" << moduleName << "' enabled" << std::endl;
    }

    void disable() {
        enabled = false;
        if (noiseFilter) {
            noiseFilter->setEnabled(false);
        }
        std::cout << "NoiseFilter: Module '" << moduleName << "' disabled" << std::endl;
    }

    bool isEnabled() const {
        return enabled;
    }

    // Process audio data - this is where SDR++ would call our filter
    void processAudio(std::complex<float>* data, int count) {
        if (!enabled || !noiseFilter) {
            return;
        }
        
        try {
            // Use our working noise filter to process the data
            noiseFilter->process(data, data, count);
        }
        catch (const std::exception& e) {
            std::cout << "NoiseFilter: Error processing audio: " << e.what() << std::endl;
        }
    }

    // Render GUI - this would be called by SDR++'s menu system
    void renderGUI() {
        if (gui && enabled) {
            gui->draw();
            
            // Check for setting changes and apply them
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

    // Test the module with sample data
    void testProcessing() {
        if (!noiseFilter) return;
        
        std::cout << "NoiseFilter: Testing processing..." << std::endl;
        
        // Generate test signal (1 kHz sine wave with noise)
        const int bufferSize = 1024;
        std::vector<std::complex<float>> testData(bufferSize);
        
        for (int i = 0; i < bufferSize; i++) {
            float t = static_cast<float>(i) / 48000.0f;
            float signal = 0.5f * std::sin(2.0f * M_PI * 1000.0f * t);  // 1 kHz tone
            float noise = 0.1f * (static_cast<float>(rand()) / RAND_MAX - 0.5f);  // Random noise
            testData[i] = std::complex<float>(signal + noise, 0.0f);
        }
        
        // Test all filter types
        const char* filterNames[] = {
            "Spectral Subtraction",
            "Adaptive Filter", 
            "Noise Blanker",
            "Frequency Domain"
        };
        
        for (int filterType = 0; filterType < 4; filterType++) {
            noiseFilter->setFilterType(static_cast<NoiseFilter::FilterType>(filterType));
            
            auto input = testData;  // Copy for processing
            noiseFilter->process(input.data(), input.data(), bufferSize);
            
            std::cout << "  " << filterNames[filterType] << ": Processed " << bufferSize << " samples" << std::endl;
        }
        
        std::cout << "NoiseFilter: Test completed successfully" << std::endl;
    }

private:
    std::string moduleName;
    bool enabled;
    std::unique_ptr<NoiseFilter> noiseFilter;
    std::unique_ptr<PluginGUI> gui;
};

// Global module instance
static std::unique_ptr<NoiseFilterModule> g_moduleInstance;

// Export functions for SDR++ module interface
extern "C" {

__declspec(dllexport) void _INIT_() {
    std::cout << "NoiseFilter: Module system initialized" << std::endl;
}

__declspec(dllexport) void* _CREATE_INSTANCE_(const char* name) {
    try {
        auto instance = std::make_unique<NoiseFilterModule>(name);
        auto ptr = instance.get();
        g_moduleInstance = std::move(instance);  // Store globally for now
        return ptr;
    }
    catch (const std::exception& e) {
        std::cout << "NoiseFilter: Failed to create instance '" << name << "': " << e.what() << std::endl;
        return nullptr;
    }
}

__declspec(dllexport) void _DELETE_INSTANCE_(void* instance) {
    try {
        if (instance == g_moduleInstance.get()) {
            g_moduleInstance.reset();
        }
    }
    catch (const std::exception& e) {
        std::cout << "NoiseFilter: Error deleting instance: " << e.what() << std::endl;
    }
}

__declspec(dllexport) void _ENABLE_(void* instance) {
    if (instance && instance == g_moduleInstance.get()) {
        g_moduleInstance->enable();
    }
}

__declspec(dllexport) void _DISABLE_(void* instance) {
    if (instance && instance == g_moduleInstance.get()) {
        g_moduleInstance->disable();
    }
}

__declspec(dllexport) void _PROCESS_AUDIO_(void* instance, void* data, int count) {
    if (instance && instance == g_moduleInstance.get()) {
        g_moduleInstance->processAudio(static_cast<std::complex<float>*>(data), count);
    }
}

__declspec(dllexport) void _RENDER_GUI_(void* instance) {
    if (instance && instance == g_moduleInstance.get()) {
        g_moduleInstance->renderGUI();
    }
}

__declspec(dllexport) void _TEST_PROCESSING_(void* instance) {
    if (instance && instance == g_moduleInstance.get()) {
        g_moduleInstance->testProcessing();
    }
}

__declspec(dllexport) void _END_() {
    g_moduleInstance.reset();
    std::cout << "NoiseFilter: Module system cleanup complete" << std::endl;
}

// DLL entry point
BOOL APIENTRY DllMain(HMODULE hModule, DWORD ul_reason_for_call, LPVOID lpReserved) {
    switch (ul_reason_for_call) {
    case DLL_PROCESS_ATTACH:
        std::cout << "NoiseFilter: DLL loaded" << std::endl;
        break;
    case DLL_PROCESS_DETACH:
        std::cout << "NoiseFilter: DLL unloaded" << std::endl;
        break;
    }
    return TRUE;
}

} // extern "C"
