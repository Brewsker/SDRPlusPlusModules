/**
 * @file main_correct_sdrpp.cpp
 * @brief Correctly implemented SDR++ Module following exact interface
 */

#include <iostream>
#include <string>
#include <memory>
// Note: We don't have access to SDR++ headers, so we'll define the interface manually

// Manually define the interface based on source code examination
namespace ModuleManager {
    struct ModuleInfo_t {
        const char* name;
        const char* description;
        const char* author;
        const int versionMajor;
        const int versionMinor;
        const int versionBuild;
        const int maxInstances;
    };

    class Instance {
    public:
        virtual ~Instance() {}
        virtual void postInit() = 0;
        virtual void enable() = 0;
        virtual void disable() = 0;
        virtual bool isEnabled() = 0;
    };
}

// Module info using the exact pattern from scanner module
extern "C" __declspec(dllexport) const ModuleManager::ModuleInfo_t _INFO_ = {
    /* Name:            */ "noise_filter",
    /* Description:     */ "Noise filtering module for SDR++",
    /* Author:          */ "Community",
    /* Version:         */ 1, 0, 0,
    /* Max instances    */ 1
};

// Module implementation following the exact pattern
class NoiseFilterModule : public ModuleManager::Instance {
public:
    NoiseFilterModule(std::string name) {
        this->name = name;
        enabled = false;
        std::cout << "NoiseFilter: Module created: " << name << std::endl;
    }

    ~NoiseFilterModule() {
        std::cout << "NoiseFilter: Module destroyed: " << name << std::endl;
    }

    void postInit() override {
        std::cout << "NoiseFilter: postInit called" << std::endl;
    }

    void enable() override {
        enabled = true;
        std::cout << "NoiseFilter: Module enabled" << std::endl;
    }

    void disable() override {
        enabled = false;
        std::cout << "NoiseFilter: Module disabled" << std::endl;
    }

    bool isEnabled() override {
        return enabled;
    }

private:
    std::string name;
    bool enabled;
};

// Module exports following the exact pattern from scanner
extern "C" {

__declspec(dllexport) void _INIT_() {
    std::cout << "NoiseFilter: _INIT_ called" << std::endl;
}

__declspec(dllexport) ModuleManager::Instance* _CREATE_INSTANCE_(std::string name) {
    std::cout << "NoiseFilter: _CREATE_INSTANCE_ called: " << name << std::endl;
    return new NoiseFilterModule(name);
}

__declspec(dllexport) void _DELETE_INSTANCE_(void* instance) {
    std::cout << "NoiseFilter: _DELETE_INSTANCE_ called" << std::endl;
    delete (NoiseFilterModule*)instance;
}

__declspec(dllexport) void _END_() {
    std::cout << "NoiseFilter: _END_ called" << std::endl;
}

} // extern "C"
