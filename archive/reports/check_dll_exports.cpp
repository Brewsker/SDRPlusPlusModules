#include <Windows.h>
#include <iostream>
#include <string>

// Load a DLL and check its exports
void checkDllExports(const std::string& dllPath) {
    std::cout << "Checking DLL: " << dllPath << std::endl;
    
    HMODULE hModule = LoadLibraryA(dllPath.c_str());
    if (!hModule) {
        std::cout << "Failed to load DLL: " << GetLastError() << std::endl;
        return;
    }
    
    std::cout << "DLL loaded successfully" << std::endl;
    
    // Check for SDR++ module exports
    std::cout << "Checking exports:" << std::endl;
    
    auto checkExport = [&](const char* name) {
        FARPROC proc = GetProcAddress(hModule, name);
        std::cout << "  " << name << ": " << (proc ? "FOUND" : "NOT FOUND") << std::endl;
        return proc != nullptr;
    };
    
    checkExport("_INIT_");
    checkExport("_CREATE_INSTANCE_");
    checkExport("_DELETE_INSTANCE_");
    checkExport("_END_");
    checkExport("_INFO_");
    
    // Try to get module info
    typedef void* (*GetInfoFunc)();
    GetInfoFunc getInfo = (GetInfoFunc)GetProcAddress(hModule, "_INFO_");
    if (getInfo) {
        void* info = getInfo();
        std::cout << "Module info pointer: " << info << std::endl;
    }
    
    FreeLibrary(hModule);
}

int main() {
    std::cout << "SDR++ Module Export Checker" << std::endl;
    std::cout << "============================" << std::endl;
    
    // Check the module DLL
    std::string dllPath = "C:\\Users\\brook\\OneDrive\\Documents\\Projects\\SDRPlusPlus\\sdrpp_windows_x64\\modules\\noise_filter_final.dll";
    checkDllExports(dllPath);
    
    std::cout << "\nPress Enter to exit...";
    std::cin.get();
    return 0;
}
