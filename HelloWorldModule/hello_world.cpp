// Debug-enabled SDR++ module with comprehensive logging
#include <string>
#include <fstream>
#include <iostream>
#include <chrono>
#include <iomanip>
#include <sstream>
#include <windows.h>

// Debug logging class
class ModuleDebugger {
private:
    std::ofstream logFile;
    bool consoleAllocated = false;
    
public:
    ModuleDebugger() {
        // Create debug console
        if (AllocConsole()) {
            consoleAllocated = true;
            freopen_s((FILE**)stdout, "CONOUT$", "w", stdout);
            freopen_s((FILE**)stderr, "CONOUT$", "w", stderr);
            freopen_s((FILE**)stdin, "CONIN$", "r", stdin);
            SetConsoleTitleA("Hello World Module Debug Console");
        }
        
        // Create log file in debug directory
        logFile.open("../../sdrModules/debug/logs/hello_world_debug.log", std::ios::app);
        log("=== MODULE DEBUG SESSION STARTED ===");
    }
    
    ~ModuleDebugger() {
        log("=== MODULE DEBUG SESSION ENDED ===");
        if (logFile.is_open()) {
            logFile.close();
        }
        if (consoleAllocated) {
            FreeConsole();
        }
    }
    
    void log(const std::string& message) {
        auto now = std::chrono::system_clock::now();
        auto time_t = std::chrono::system_clock::to_time_t(now);
        auto ms = std::chrono::duration_cast<std::chrono::milliseconds>(
            now.time_since_epoch()) % 1000;
        
        std::stringstream ss;
        ss << "[" << std::put_time(std::localtime(&time_t), "%H:%M:%S") 
           << "." << std::setfill('0') << std::setw(3) << ms.count() 
           << "] " << message;
        
        std::string timestamped = ss.str();
        
        // Log to console
        std::cout << timestamped << std::endl;
        
        // Log to file
        if (logFile.is_open()) {
            logFile << timestamped << std::endl;
            logFile.flush();
        }
        
        // Log to Windows debug output
        OutputDebugStringA((timestamped + "\n").c_str());
    }
};

// Global debugger instance
static ModuleDebugger* g_debugger = nullptr;

// Minimal module info structure
struct ModuleInfo_t {
    const char* name;
    const char* description; 
    const char* author;
    int version[3];
    int maxInstances;
};

// Export with C linkage
extern "C" {
    __declspec(dllexport) ModuleInfo_t _INFO_ = {
        "hello_world",
        "Hello World Debug Test Module",
        "Debug Author", 
        {0, 1, 0},
        1
    };

    __declspec(dllexport) void _INIT_() {
        g_debugger = new ModuleDebugger();
        g_debugger->log("_INIT_ called - Module initialization starting");
        g_debugger->log("Module info: hello_world v0.1.0");
        g_debugger->log("_INIT_ completed successfully");
    }

    __declspec(dllexport) void* _CREATE_INSTANCE_(const char* name) {
        if (g_debugger) {
            g_debugger->log("_CREATE_INSTANCE_ called with name: " + std::string(name ? name : "NULL"));
        }
        
        try {
            auto instance = new std::string(name ? name : "unnamed");
            if (g_debugger) {
                g_debugger->log("Instance created successfully at address: " + 
                    std::to_string(reinterpret_cast<uintptr_t>(instance)));
            }
            return instance;
        } catch (const std::exception& e) {
            if (g_debugger) {
                g_debugger->log("ERROR in _CREATE_INSTANCE_: " + std::string(e.what()));
            }
            return nullptr;
        }
    }

    __declspec(dllexport) void _DELETE_INSTANCE_(void* instance) {
        if (g_debugger) {
            g_debugger->log("_DELETE_INSTANCE_ called with address: " + 
                std::to_string(reinterpret_cast<uintptr_t>(instance)));
        }
        
        try {
            if (instance) {
                delete static_cast<std::string*>(instance);
                if (g_debugger) {
                    g_debugger->log("Instance deleted successfully");
                }
            } else {
                if (g_debugger) {
                    g_debugger->log("WARNING: _DELETE_INSTANCE_ called with NULL pointer");
                }
            }
        } catch (const std::exception& e) {
            if (g_debugger) {
                g_debugger->log("ERROR in _DELETE_INSTANCE_: " + std::string(e.what()));
            }
        }
    }

    __declspec(dllexport) void _END_() {
        if (g_debugger) {
            g_debugger->log("_END_ called - Module cleanup starting");
            delete g_debugger;
            g_debugger = nullptr;
        }
    }
}
