/**
 * @file main_sdrpp_module.cpp
 * @brief Complete SDR++ Noise Filter Module - Full integration with SDR++ framework
 * @author Your Name
 * @date 2025
 */

// Conditional compilation - include SDR++ headers only if available
#ifdef BUILDING_SDR_MODULE
    // Try to include SDR++ headers, but handle missing dependencies gracefully
    #ifdef HAVE_SDRPP_HEADERS
        #include <imgui.h>
        #include <module.h>
        #include <gui/gui.h>
        #include <signal_path/signal_path.h>
        #include <core.h>
        #include <gui/style.h>
        #include <config.h>
        #include <options.h>
        #include <signal_path/vfo_manager.h>
        #include <gui/widgets/waterfall.h>
        #include <dsp/stream.h>
        #include <dsp/types.h>
        #include <dsp/buffer/ring_buffer.h>
        #include <dsp/sink/handler_sink.h>
    #else
        // Minimal stub definitions for missing SDR++ headers
        #include <memory>
        #include <string>
        #include <functional>
        #include <vector>
        #include <complex>
        
        // Stub structures
        namespace dsp {
            template<typename T>
            struct complex_t {
                float re, im;
            };
            
            namespace sink {
                template<typename T>
                class Handler {
                public:
                    void init(void* ctx) {}
                    void setInput(void* input) {}
                    void start() {}
                    void stop() {}
                };
                
                template<typename T>
                struct handler_data_t {
                    void* ctx;
                    std::function<void(T*, int, void*)> handler;
                };
            }
        }
        
        namespace ModuleManager {
            class Instance {
            public:
                virtual ~Instance() = default;
                virtual void postInit() {}
                virtual void enable() {}
                virtual void disable() {}
                virtual bool isEnabled() { return false; }
                virtual void start() {}
                virtual void stop() {}
                virtual void tune(double freq) {}
                virtual void menuHandler() {}
            };
        }
        
        struct VFO {
            double getSampleRate() { return 48000.0; }
            void* output = nullptr;
        };
        
        struct ConfigManager {
            std::string conf;
            void acquire() {}
            void release(bool save = false) {}
            void setPath(const std::string& path) {}
            void load(const std::string& def) {}
            void enableAutoSave() {}
            void disableAutoSave() {}
            void save() {}
        };
        
        namespace gui {
            struct menu {
                static void registerEntry(const std::string& name, void(*handler)(void*), void* ctx, void* icon) {}
                static void removeEntry(const std::string& name) {}
            };
        }
        
        namespace sigpath {
            struct vfoManager {
                static VFO* createVFO(const std::string& name, int ref, int offset, int bw, int maxBw, int minBw, int defBw, bool exclusive) {
                    return new VFO();
                }
                static void deleteVFO(VFO* vfo) { delete vfo; }
            };
        }
        
        namespace core {
            struct args_t {
                std::string operator[](const std::string& key) { return ""; }
                std::string s() { return ""; }
            };
            args_t args;
        }
        
        // Logging stubs
        namespace spdlog {
            template<typename... Args>
            void info(const std::string& fmt, Args&&... args) {}
            template<typename... Args>
            void error(const std::string& fmt, Args&&... args) {}
            template<typename... Args>
            void debug(const std::string& fmt, Args&&... args) {}
        }
        
        struct json {
            json(std::initializer_list<int> list) {}
        };
        
        #define SDRPP_MOD_INFO struct ModuleInfo { const char* name; const char* description; const char* author; int version[3]; int maxInstances; } moduleInfo =
    #endif
#else
    // Standalone compilation without SDR++ dependencies
    #include <memory>
    #include <string>
    #include <functional>
    #include <vector>
    #include <complex>
    #include <iostream>
#endif

#include "../include/NoiseFilter.h"
#include "gui/PluginGUI.h"

#define CONCAT(a, b) ((std::string(a) + b).c_str())

SDRPP_MOD_INFO{
    /* Name:            */ "noise_filter",
    /* Description:     */ "Advanced traditional noise filtering for SDR signals",
    /* Author:          */ "SDR++ Community",
    /* Version:         */ 1, 0, 0,
    /* Max instances    */ -1
};

ConfigManager config;

class NoiseFilterModule : public ModuleManager::Instance {
public:
    NoiseFilterModule(std::string name) {
        this->name = name;
        sampleRate = 48000.0;
        
        // Initialize noise filter with our proven algorithms
        noiseFilter = std::make_unique<NoiseFilter>();
        noiseFilter->init(sampleRate);
        
        // Initialize stream processing
        handler.ctx = this;
        handler.handler = streamHandler;
        
        // Initialize sink for processing audio stream
        sink.init(&handler);
        
        // Initialize GUI
        gui = std::make_unique<PluginGUI>(name, noiseFilter.get());
        
        // Load configuration
        loadConfig();
        
        // Register menu entry
        gui::menu.registerEntry(name, menuHandler, this, NULL);
        
        // Create VFO for frequency control
        vfo = sigpath::vfoManager.createVFO(name, ImGuiWaterfallVFO::REF_CENTER, 0, 200000, 200000, 50000, 200000, false);
        
        spdlog::info("NoiseFilter: Module '{}' created successfully", name);
    }

    ~NoiseFilterModule() {
        stop();
        gui::menu.removeEntry(name);
        if (vfo) {
            sigpath::vfoManager.deleteVFO(vfo);
        }
        spdlog::info("NoiseFilter: Module '{}' destroyed", name);
    }

    void postInit() override {
        // Post-initialization - configure based on current sample rate
        if (vfo) {
            sampleRate = vfo->getSampleRate();
            noiseFilter->init(sampleRate);
            spdlog::info("NoiseFilter: Initialized with sample rate {} Hz", sampleRate);
        }
    }

    void enable() override {
        enabled = true;
        if (vfo) {
            sink.setInput(vfo->output);
            sink.start();
        }
        spdlog::info("NoiseFilter: Module '{}' enabled", name);
    }

    void disable() override {
        enabled = false;
        sink.stop();
        sink.setInput(nullptr);
        spdlog::info("NoiseFilter: Module '{}' disabled", name);
    }

    bool isEnabled() override {
        return enabled;
    }

    void start() override {
        if (enabled && noiseFilter) {
            noiseFilter->start();
        }
    }

    void stop() override {
        if (noiseFilter) {
            noiseFilter->stop();
        }
        sink.stop();
    }

    void tune(double freq) override {
        // VFO tuning is handled automatically by SDR++
        this->centerFreq = freq;
    }

    void menuHandler() override {
        if (gui) {
            gui->draw();
            
            // Check if settings changed and apply them
            if (gui->hasSettingsChanged()) {
                auto filterType = static_cast<NoiseFilter::FilterType>(gui->getFilterType());
                float threshold = gui->getThreshold();
                float strength = gui->getStrength();
                
                if (noiseFilter) {
                    noiseFilter->setFilterType(filterType);
                    noiseFilter->setThreshold(threshold);
                    noiseFilter->setStrength(strength);
                }
                
                // Save configuration
                saveConfig();
            }
        }
    }

private:
    static void menuHandler(void* ctx) {
        NoiseFilterModule* _this = (NoiseFilterModule*)ctx;
        _this->menuHandler();
    }

    static void streamHandler(dsp::complex_t* data, int count, void* ctx) {
        NoiseFilterModule* _this = (NoiseFilterModule*)ctx;
        
        if (!_this->enabled || !_this->noiseFilter) {
            return;
        }
        
        // Process the audio data through our noise filter
        try {
            std::vector<std::complex<float>> input(count);
            std::vector<std::complex<float>> output(count);
            
            // Convert from SDR++ complex format to std::complex
            for (int i = 0; i < count; i++) {
                input[i] = std::complex<float>(data[i].re, data[i].im);
            }
            
            // Process through noise filter
            _this->noiseFilter->process(input.data(), output.data(), count);
            
            // Convert back to SDR++ format
            for (int i = 0; i < count; i++) {
                data[i].re = output[i].real();
                data[i].im = output[i].imag();
            }
        }
        catch (const std::exception& e) {
            spdlog::error("NoiseFilter: Error processing stream: {}", e.what());
        }
    }

    void loadConfig() {
        config.acquire();
        
        if (config.conf.contains(name)) {
            auto& cfg = config.conf[name];
            
            // Load filter settings
            if (cfg.contains("filterType")) {
                int filterType = cfg["filterType"];
                if (noiseFilter) {
                    noiseFilter->setFilterType(static_cast<NoiseFilter::FilterType>(filterType));
                }
                if (gui) {
                    gui->setFilterType(filterType);
                }
            }
            
            if (cfg.contains("threshold")) {
                float threshold = cfg["threshold"];
                if (noiseFilter) {
                    noiseFilter->setThreshold(threshold);
                }
                if (gui) {
                    gui->setThreshold(threshold);
                }
            }
            
            if (cfg.contains("strength")) {
                float strength = cfg["strength"];
                if (noiseFilter) {
                    noiseFilter->setStrength(strength);
                }
                if (gui) {
                    gui->setStrength(strength);
                }
            }
            
            if (cfg.contains("enabled")) {
                enabled = cfg["enabled"];
            }
        }
        
        config.release();
        spdlog::debug("NoiseFilter: Configuration loaded for '{}'", name);
    }

    void saveConfig() {
        if (!noiseFilter || !gui) return;
        
        config.acquire();
        
        config.conf[name]["filterType"] = static_cast<int>(noiseFilter->getFilterType());
        config.conf[name]["threshold"] = noiseFilter->getThreshold();
        config.conf[name]["strength"] = noiseFilter->getStrength();
        config.conf[name]["enabled"] = enabled;
        
        config.release(true);
        spdlog::debug("NoiseFilter: Configuration saved for '{}'", name);
    }

    std::string name;
    bool enabled = false;
    double sampleRate;
    double centerFreq = 0.0;
    
    // Core components
    std::unique_ptr<NoiseFilter> noiseFilter;
    std::unique_ptr<PluginGUI> gui;
    
    // SDR++ integration
    VFO* vfo = nullptr;
    dsp::sink::Handler<dsp::complex_t> sink;
    dsp::sink::handler_data_t<dsp::complex_t> handler;
};

MOD_EXPORT void _INIT_() {
    json def = json({});
    config.setPath(core::args["root"].s() + "/noise_filter_config.json");
    config.load(def);
    config.enableAutoSave();
    spdlog::info("NoiseFilter: Module initialized");
}

MOD_EXPORT ModuleManager::Instance* _CREATE_INSTANCE_(std::string name) {
    try {
        return new NoiseFilterModule(name);
    }
    catch (const std::exception& e) {
        spdlog::error("NoiseFilter: Failed to create instance '{}': {}", name, e.what());
        return nullptr;
    }
}

MOD_EXPORT void _DELETE_INSTANCE_(void* instance) {
    try {
        delete (NoiseFilterModule*)instance;
    }
    catch (const std::exception& e) {
        spdlog::error("NoiseFilter: Error deleting instance: {}", e.what());
    }
}

MOD_EXPORT void _END_() {
    config.disableAutoSave();
    config.save();
    spdlog::info("NoiseFilter: Module cleanup complete");
}
