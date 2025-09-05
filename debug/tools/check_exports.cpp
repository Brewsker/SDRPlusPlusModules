#include <windows.h>
#include <iostream>
#include <string>
#include <vector>

// Function to get DLL exports
std::vector<std::string> getDllExports(const std::string& dllPath) {
    std::vector<std::string> exports;
    
    HMODULE hMod = LoadLibraryA(dllPath.c_str());
    if (!hMod) {
        std::cout << "Failed to load DLL: " << dllPath << std::endl;
        std::cout << "Error code: " << GetLastError() << std::endl;
        return exports;
    }
    
    // Check for required SDR++ exports
    const char* requiredExports[] = {
        "_INIT_", "_CREATE_INSTANCE_", "_DELETE_INSTANCE_", "_END_", "_INFO_"
    };
    
    std::cout << "Checking exports for: " << dllPath << std::endl;
    std::cout << "----------------------------------------" << std::endl;
    
    for (const char* exportName : requiredExports) {
        FARPROC proc = GetProcAddress(hMod, exportName);
        if (proc) {
            std::cout << "[OK] " << exportName << " found at 0x" 
                      << std::hex << reinterpret_cast<uintptr_t>(proc) << std::dec << std::endl;
            exports.push_back(exportName);
        } else {
            std::cout << "[MISSING] " << exportName << std::endl;
        }
    }
    
    std::cout << "----------------------------------------" << std::endl;
    std::cout << "Found " << exports.size() << " of 5 required exports" << std::endl;
    
    // Test loading the module info
    typedef struct {
        const char* name;
        const char* description;
        const char* author;
        int version[3];
        int maxInstances;
    } ModuleInfo_t;
    
    FARPROC infoProc = GetProcAddress(hMod, "_INFO_");
    if (infoProc) {
        ModuleInfo_t* info = reinterpret_cast<ModuleInfo_t*>(infoProc);
        std::cout << "\nModule Info:" << std::endl;
        std::cout << "  Name: " << (info->name ? info->name : "NULL") << std::endl;
        std::cout << "  Description: " << (info->description ? info->description : "NULL") << std::endl;
        std::cout << "  Author: " << (info->author ? info->author : "NULL") << std::endl;
        std::cout << "  Version: " << info->version[0] << "." << info->version[1] << "." << info->version[2] << std::endl;
        std::cout << "  Max Instances: " << info->maxInstances << std::endl;
    }
    
    // Test basic function calls
    std::cout << "\nTesting function calls:" << std::endl;
    
    FARPROC initProc = GetProcAddress(hMod, "_INIT_");
    if (initProc) {
        std::cout << "[TEST] Calling _INIT_..." << std::endl;
        try {
            typedef void (*InitFunc)();
            InitFunc init = reinterpret_cast<InitFunc>(initProc);
            init();
            std::cout << "[TEST] _INIT_ completed successfully" << std::endl;
        } catch (...) {
            std::cout << "[TEST] _INIT_ threw an exception" << std::endl;
        }
    }
    
    FreeLibrary(hMod);
    return exports;
}

int main(int argc, char* argv[]) {
    std::cout << "========================================" << std::endl;
    std::cout << "SDR++ Module Export Checker" << std::endl;
    std::cout << "========================================" << std::endl;
    
    std::string dllPath;
    if (argc > 1) {
        dllPath = argv[1];
    } else {
        dllPath = "build\\modules\\Release\\hello_world.dll";
    }
    
    auto exports = getDllExports(dllPath);
    
    std::cout << "\nSummary:" << std::endl;
    if (exports.size() == 5) {
        std::cout << "[SUCCESS] All required exports found - module should load in SDR++" << std::endl;
    } else {
        std::cout << "[WARNING] Missing exports - module may not load properly" << std::endl;
    }
    
    std::cout << "\nPress Enter to exit..." << std::endl;
    std::cin.get();
    
    return 0;
}
