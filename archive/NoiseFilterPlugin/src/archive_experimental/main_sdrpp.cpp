/**
 * @file main_sdrpp.cpp
 * @brief SDR++ Noise Filter Plugin - Main entry point
 * @author Your Name
 * @date 2025
 */

#define _USE_MATH_DEFINES
#include <cmath>

#ifdef SDRPP_HEADERS_AVAILABLE
// Real SDR++ includes
#include <imgui.h>
#include <module.h>
#include <gui/gui.h>
#include <signal_path/vfo_manager.h>
#include <signal_path/signal_path.h>
#include <core.h>
#include <gui/style.h>
#include <config.h>
#include <options.h>
#else
// Simplified includes for standalone compilation
#include <string>
#include <memory>
#endif

#include "../include/NoiseFilter.h"
#include "gui/PluginGUI.h"

#ifdef SDRPP_HEADERS_AVAILABLE
// Real SDR++ module info
SDRPP_MOD_INFO{
    /* Name:            */ "noise_filter",
    /* Description:     */ "Traditional noise filtering and reduction module",
    /* Author:          */ "Your Name",
    /* Version:         */ 1, 0, 0,
    /* Max instances    */ -1
};

ConfigManager config;
#else
// Placeholder for standalone compilation
struct ModuleInfo {
    const char* name;
    const char* description;
    const char* author;
    int version[3];
    int maxInstances;
};

ModuleInfo moduleInfo = {
    "noise_filter",
    "Traditional noise filtering and reduction module",
    "Your Name",
    {1, 0, 0},
    -1
};

class ConfigManager {
public:
    void acquire() {}
    void release() {}
    bool conf_exists(const std::string& key) { return false; }
    template<typename T>
    T conf_get(const std::string& key, T defaultValue) { return defaultValue; }
    template<typename T>
    void conf_set(const std::string& key, const T& value) {}
};

ConfigManager config;
#endif

class NoiseFilterModule : public ModuleManager::Instance {
public:
    NoiseFilterModule(std::string name) {
        this->name = name;
        
        // Initialize noise filter
        noiseFilter = std::make_unique<NoiseFilter>();
        noiseFilter->setSampleRate(48000.0); // Default sample rate
        
        // Initialize GUI
        gui = std::make_unique<PluginGUI>(name, noiseFilter.get());
        
        // Load configuration
        loadConfig();
        
        // Register menu entry
        gui::menu.registerEntry(name, menuHandler, this, NULL);
        
        // Initialize VFO connection
        vfo = sigpath::vfoManager.createVFO(name, ImGui::WaterfallVFO::REF_CENTER, 0, 200000, 200000, 50000, 200000, false);
    }

    ~NoiseFilterModule() {
        // Save configuration
        saveConfig();
        
        // Clean up VFO
        if (vfo) {
            sigpath::vfoManager.deleteVFO(vfo);
        }
        
        // Remove menu entry
        gui::menu.removeEntry(name);
    }

    void postInit() {}

    void enable() {
        enabled = true;
        if (noiseFilter) {
            noiseFilter->setEnabled(true);
        }
        if (vfo) {
            vfo->setReference(ImGui::WaterfallVFO::REF_CENTER);
        }
    }

    void disable() {
        enabled = false;
        if (noiseFilter) {
            noiseFilter->setEnabled(false);
        }
    }

    bool isEnabled() {
        return enabled;
    }

private:
    static void menuHandler(void* ctx) {
        NoiseFilterModule* _this = (NoiseFilterModule*)ctx;
        
        if (!_this->enabled) {
            style::beginDisabled();
        }
        
        // Filter type selection
        const char* filterTypeNames[] = {
            "Spectral Subtraction",
            "Adaptive Filter", 
            "Noise Blanker",
            "Frequency Domain"
        };
        
        int currentFilterType = static_cast<int>(_this->noiseFilter->getFilterType());
        if (ImGui::Combo("Filter Type", &currentFilterType, filterTypeNames, 4)) {
            _this->noiseFilter->setFilterType(static_cast<NoiseFilter::FilterType>(currentFilterType));
        }
        
        // Threshold control
        float threshold = _this->noiseFilter->getThreshold();
        if (ImGui::SliderFloat("Threshold", &threshold, 0.001f, 1.0f, "%.3f")) {
            _this->noiseFilter->setThreshold(threshold);
        }
        
        // Strength control (alpha parameter)
        float strength = _this->noiseFilter->getStrength();
        if (ImGui::SliderFloat("Strength", &strength, 0.1f, 1.0f, "%.2f")) {
            _this->noiseFilter->setStrength(strength);
        }
        
        // Bandwidth control
        float bandwidth = _this->noiseFilter->getBandwidth();
        if (ImGui::SliderFloat("Bandwidth", &bandwidth, 1000.0f, 100000.0f, "%.0f Hz")) {
            _this->noiseFilter->setBandwidth(bandwidth);
        }
        
        // Status information
        ImGui::Separator();
        ImGui::Text("Status: %s", _this->noiseFilter->isEnabled() ? "Active" : "Inactive");
        ImGui::Text("Sample Rate: %.0f Hz", _this->noiseFilter->getSampleRate());
        
        // Enable/Disable button
        if (ImGui::Button(_this->noiseFilter->isEnabled() ? "Disable Filter" : "Enable Filter")) {
            _this->noiseFilter->setEnabled(!_this->noiseFilter->isEnabled());
        }
        
        if (!_this->enabled) {
            style::endDisabled();
        }
    }
    
    void loadConfig() {
        config.acquire();
        if (config.conf.contains(name)) {
            auto& cfg = config.conf[name];
            if (cfg.contains("filterType")) {
                noiseFilter->setFilterType(static_cast<NoiseFilter::FilterType>((int)cfg["filterType"]));
            }
            if (cfg.contains("threshold")) {
                noiseFilter->setThreshold(cfg["threshold"]);
            }
            if (cfg.contains("strength")) {
                noiseFilter->setStrength(cfg["strength"]);
            }
            if (cfg.contains("bandwidth")) {
                noiseFilter->setBandwidth(cfg["bandwidth"]);
            }
        }
        config.release();
    }
    
    void saveConfig() {
        config.acquire();
        config.conf[name]["filterType"] = static_cast<int>(noiseFilter->getFilterType());
        config.conf[name]["threshold"] = noiseFilter->getThreshold();
        config.conf[name]["strength"] = noiseFilter->getStrength();
        config.conf[name]["bandwidth"] = noiseFilter->getBandwidth();
        config.release(true);
    }

    std::string name;
    bool enabled = false;
    std::unique_ptr<NoiseFilter> noiseFilter;
    std::unique_ptr<PluginGUI> gui;
    VFO* vfo = nullptr;
};

MOD_EXPORT void _INIT_() {
    json def = json({});
    config.setPath(core::args["root"].s() + "/noise_filter_config.json");
    config.load(def);
    config.enableAutoSave();
}

MOD_EXPORT ModuleManager::Instance* _CREATE_INSTANCE_(std::string name) {
    return new NoiseFilterModule(name);
}

MOD_EXPORT void _DELETE_INSTANCE_(void* instance) {
    delete (NoiseFilterModule*)instance;
}

MOD_EXPORT void _END_() {
    config.disableAutoSave();
    config.save();
}
