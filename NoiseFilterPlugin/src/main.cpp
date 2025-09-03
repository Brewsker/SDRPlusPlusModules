/**
 * @file main.cpp
 * @brief SDR++ Noise Filter Plugin - Main entry point
 * @author Your Name
 * @date 2025
 * 
 * This file implements the main entry point for the SDR++ noise filter plugin.
 * It provides the required export functions and module lifecycle management.
 */

#include <imgui.h>
#include <module.h>
#include <gui/gui.h>
#include <signal_path/signal_path.h>
#include <core.h>
#include <gui/style.h>
#include <config.h>
#include <options.h>
#include "NoiseFilter.h"
#include "gui/PluginGUI.h"

#define CONCAT(a, b) ((std::string(a) + b).c_str())

SDRPP_MOD_INFO{
    /* Name:            */ "noise_filter",
    /* Description:     */ "Advanced noise filtering and removal for SDR signals",
    /* Author:          */ "Your Name",
    /* Version:         */ 0, 1, 0,
    /* Max instances    */ -1
};

ConfigManager config;

class NoiseFilterModule : public ModuleManager::Instance {
public:
    NoiseFilterModule(std::string name) {
        this->name = name;
        vfo = sigpath::vfoManager.createVFO(name, ImGui::WaterfallVFO::REF_CENTER, 0, 200000, 200000, 50000, 200000, false);
        
        // Initialize noise filter
        noiseFilter = std::make_unique<NoiseFilter>();
        
        // Initialize GUI
        gui = std::make_unique<PluginGUI>(name, noiseFilter.get());
        
        // Load configuration
        config.acquire();
        if (!config.conf.contains(name)) {
            config.conf[name]["enabled"] = false;
            config.conf[name]["filterType"] = 0;
            config.conf[name]["threshold"] = -60.0f;
            config.conf[name]["strength"] = 0.5f;
        }
        
        enabled = config.conf[name]["enabled"];
        filterType = config.conf[name]["filterType"];
        threshold = config.conf[name]["threshold"];
        strength = config.conf[name]["strength"];
        config.release();
        
        // Initialize DSP components
        noiseFilter->init(vfo->output.sampleRate);
        noiseFilter->setFilterType(filterType);
        noiseFilter->setThreshold(threshold);
        noiseFilter->setStrength(strength);
        
        // Connect signal path
        vfo->output.bindStream(&noiseFilter->input);
        
        gui->setMenuWidth(getMenuWidth(name));
        gui->registerWaterfallVFO(vfo);
    }

    ~NoiseFilterModule() {
        stop();
        sigpath::vfoManager.deleteVFO(vfo);
    }

    void postInit() override {}

    void enable() override {
        double bw = gui->getBandwidth();
        vfo->setBandwidth(bw);
        vfo->setReference(ImGui::WaterfallVFO::REF_CENTER);
        enabled = true;
    }

    void disable() override {
        enabled = false;
    }

    bool isEnabled() override {
        return enabled;
    }

    void start() override {
        noiseFilter->start();
    }

    void stop() override {
        noiseFilter->stop();
    }

    void tune(double freq) override {
        if (vfo != NULL) {
            vfo->setOffset(freq);
        }
    }

    void menuHandler() override {
        gui->draw();
        
        // Save configuration if settings changed
        if (gui->hasSettingsChanged()) {
            config.acquire();
            config.conf[name]["filterType"] = gui->getFilterType();
            config.conf[name]["threshold"] = gui->getThreshold();
            config.conf[name]["strength"] = gui->getStrength();
            config.release(true);
        }
    }

    void bindStream(dsp::stream<dsp::complex_t>* stream) override {
        noiseFilter->output.bindStream(stream);
    }

    void unbindStream() override {
        noiseFilter->output.unbindStream();
    }

private:
    std::string name;
    bool enabled = false;
    int filterType = 0;
    float threshold = -60.0f;
    float strength = 0.5f;
    
    VFOManager::VFO* vfo;
    std::unique_ptr<NoiseFilter> noiseFilter;
    std::unique_ptr<PluginGUI> gui;
};

MOD_EXPORT void _INIT_() {
    config.setPath(options::opts.root + "/noise_filter_config.json");
    config.load();
    config.enableAutoSave();
}

MOD_EXPORT ModuleManager::Instance* _CREATE_INSTANCE_(std::string name) {
    return new NoiseFilterModule(name);
}

MOD_EXPORT void _DELETE_INSTANCE_(ModuleManager::Instance* instance) {
    delete (NoiseFilterModule*)instance;
}

MOD_EXPORT void _END_() {
    config.disableAutoSave();
    config.save();
}
