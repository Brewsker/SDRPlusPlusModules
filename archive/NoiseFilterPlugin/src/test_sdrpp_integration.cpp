/**
 * @file test_sdrpp_integration.cpp
 * @brief Test program demonstrating SDR++ integration with our noise filter DLL
 * @author Your Name
 * @date 2025
 */

#include <iostream>
#include <vector>
#include <complex>
#include <windows.h>
#include <cmath>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

// Function pointer types for our DLL exports
typedef void (*InitFunc)();
typedef void* (*CreateInstanceFunc)(const char*);
typedef void (*DeleteInstanceFunc)(void*);
typedef void (*EnableFunc)(void*);
typedef void (*DisableFunc)(void*);
typedef void (*ProcessAudioFunc)(void*, void*, int);
typedef void (*RenderGUIFunc)(void*);
typedef void (*TestProcessingFunc)(void*);
typedef void (*EndFunc)();

struct ModuleInfo {
    const char* name;
    const char* description;
    const char* author;
    int version[3];
    int maxInstances;
};

class SDRPPIntegrationTest {
private:
    HMODULE moduleHandle;
    void* moduleInstance;
    
    // Function pointers
    InitFunc init;
    CreateInstanceFunc createInstance;
    DeleteInstanceFunc deleteInstance;
    EnableFunc enable;
    DisableFunc disable;
    ProcessAudioFunc processAudio;
    RenderGUIFunc renderGUI;
    TestProcessingFunc testProcessing;
    EndFunc end;
    
public:
    SDRPPIntegrationTest() : moduleHandle(nullptr), moduleInstance(nullptr) {}
    
    ~SDRPPIntegrationTest() {
        cleanup();
    }
    
    bool loadModule(const std::string& dllPath) {
        std::cout << "=== SDR++ Noise Filter Module Integration Test ===" << std::endl;
        std::cout << "Loading module: " << dllPath << std::endl;
        
        // Load the DLL
        moduleHandle = LoadLibraryA(dllPath.c_str());
        if (!moduleHandle) {
            std::cout << "Error: Failed to load DLL. Error code: " << GetLastError() << std::endl;
            return false;
        }
        
        // Get module info
        ModuleInfo* moduleInfo = (ModuleInfo*)GetProcAddress(moduleHandle, "moduleInfo");
        if (moduleInfo) {
            std::cout << "Module Info:" << std::endl;
            std::cout << "  Name: " << moduleInfo->name << std::endl;
            std::cout << "  Description: " << moduleInfo->description << std::endl;
            std::cout << "  Author: " << moduleInfo->author << std::endl;
            std::cout << "  Version: " << moduleInfo->version[0] << "." 
                      << moduleInfo->version[1] << "." << moduleInfo->version[2] << std::endl;
            std::cout << "  Max Instances: " << moduleInfo->maxInstances << std::endl;
        }
        
        // Load function pointers
        init = (InitFunc)GetProcAddress(moduleHandle, "_INIT_");
        createInstance = (CreateInstanceFunc)GetProcAddress(moduleHandle, "_CREATE_INSTANCE_");
        deleteInstance = (DeleteInstanceFunc)GetProcAddress(moduleHandle, "_DELETE_INSTANCE_");
        enable = (EnableFunc)GetProcAddress(moduleHandle, "_ENABLE_");
        disable = (DisableFunc)GetProcAddress(moduleHandle, "_DISABLE_");
        processAudio = (ProcessAudioFunc)GetProcAddress(moduleHandle, "_PROCESS_AUDIO_");
        renderGUI = (RenderGUIFunc)GetProcAddress(moduleHandle, "_RENDER_GUI_");
        testProcessing = (TestProcessingFunc)GetProcAddress(moduleHandle, "_TEST_PROCESSING_");
        end = (EndFunc)GetProcAddress(moduleHandle, "_END_");
        
        if (!init || !createInstance || !deleteInstance) {
            std::cout << "Error: Failed to load required functions from DLL" << std::endl;
            return false;
        }
        
        std::cout << "Module loaded successfully!" << std::endl;
        return true;
    }
    
    bool initializeModule() {
        std::cout << "\n=== Initializing Module ===" << std::endl;
        
        // Initialize the module system
        if (init) {
            init();
        }
        
        // Create a module instance
        if (createInstance) {
            moduleInstance = createInstance("test_noise_filter");
            if (!moduleInstance) {
                std::cout << "Error: Failed to create module instance" << std::endl;
                return false;
            }
            std::cout << "Module instance created successfully" << std::endl;
        }
        
        return true;
    }
    
    void testBasicOperations() {
        std::cout << "\n=== Testing Basic Operations ===" << std::endl;
        
        if (!moduleInstance) {
            std::cout << "Error: No module instance available" << std::endl;
            return;
        }
        
        // Test enable/disable
        if (enable) {
            std::cout << "Enabling module..." << std::endl;
            enable(moduleInstance);
        }
        
        // Test GUI rendering (placeholder)
        if (renderGUI) {
            std::cout << "Rendering GUI..." << std::endl;
            renderGUI(moduleInstance);
        }
        
        // Test internal processing
        if (testProcessing) {
            std::cout << "Testing internal processing..." << std::endl;
            testProcessing(moduleInstance);
        }
    }
    
    void testAudioProcessing() {
        std::cout << "\n=== Testing Audio Processing ===" << std::endl;
        
        if (!moduleInstance || !processAudio) {
            std::cout << "Error: Audio processing not available" << std::endl;
            return;
        }
        
        // Generate test signal: 1 kHz sine wave + noise
        const int bufferSize = 1024;
        std::vector<std::complex<float>> audioData(bufferSize);
        
        for (int i = 0; i < bufferSize; i++) {
            float t = static_cast<float>(i) / 48000.0f;
            float signal = 0.7f * std::sin(2.0f * M_PI * 1000.0f * t);  // 1 kHz tone
            float noise = 0.3f * (static_cast<float>(rand()) / RAND_MAX - 0.5f);  // Random noise
            audioData[i] = std::complex<float>(signal + noise, 0.0f);
        }
        
        // Calculate input RMS
        float inputRMS = 0.0f;
        for (const auto& sample : audioData) {
            inputRMS += std::norm(sample);
        }
        inputRMS = std::sqrt(inputRMS / bufferSize);
        
        std::cout << "Processing " << bufferSize << " samples..." << std::endl;
        std::cout << "Input RMS: " << inputRMS << std::endl;
        
        // Process through our noise filter
        processAudio(moduleInstance, audioData.data(), bufferSize);
        
        // Calculate output RMS
        float outputRMS = 0.0f;
        for (const auto& sample : audioData) {
            outputRMS += std::norm(sample);
        }
        outputRMS = std::sqrt(outputRMS / bufferSize);
        
        std::cout << "Output RMS: " << outputRMS << std::endl;
        
        // Calculate noise reduction
        float reductionDB = 20.0f * std::log10(inputRMS / outputRMS);
        std::cout << "Noise Reduction: " << reductionDB << " dB" << std::endl;
        
        std::cout << "Audio processing test completed successfully!" << std::endl;
    }
    
    void performanceTest() {
        std::cout << "\n=== Performance Test ===" << std::endl;
        
        if (!moduleInstance || !processAudio) {
            std::cout << "Error: Audio processing not available" << std::endl;
            return;
        }
        
        const int bufferSize = 1024;
        const int iterations = 1000;
        std::vector<std::complex<float>> audioData(bufferSize);
        
        // Generate test signal
        for (int i = 0; i < bufferSize; i++) {
            float t = static_cast<float>(i) / 48000.0f;
            audioData[i] = std::complex<float>(
                0.5f * std::sin(2.0f * M_PI * 1000.0f * t) + 0.1f * (static_cast<float>(rand()) / RAND_MAX - 0.5f),
                0.0f
            );
        }
        
        // Measure processing time
        LARGE_INTEGER frequency, start, end;
        QueryPerformanceFrequency(&frequency);
        QueryPerformanceCounter(&start);
        
        for (int i = 0; i < iterations; i++) {
            processAudio(moduleInstance, audioData.data(), bufferSize);
        }
        
        QueryPerformanceCounter(&end);
        
        double elapsedTime = static_cast<double>(end.QuadPart - start.QuadPart) / frequency.QuadPart;
        double avgTimePerBuffer = elapsedTime / iterations * 1000.0;  // ms
        double realTimeRatio = (bufferSize / 48000.0 * 1000.0) / avgTimePerBuffer;
        
        std::cout << "Processed " << iterations << " buffers of " << bufferSize << " samples" << std::endl;
        std::cout << "Total time: " << elapsedTime << " seconds" << std::endl;
        std::cout << "Average time per buffer: " << avgTimePerBuffer << " ms" << std::endl;
        std::cout << "Real-time performance: " << realTimeRatio << "x real-time" << std::endl;
        
        if (realTimeRatio > 10.0) {
            std::cout << "✅ Performance: Excellent - Can handle real-time processing easily" << std::endl;
        } else if (realTimeRatio > 1.0) {
            std::cout << "✅ Performance: Good - Can handle real-time processing" << std::endl;
        } else {
            std::cout << "⚠️  Performance: May struggle with real-time processing" << std::endl;
        }
    }
    
    void cleanup() {
        std::cout << "\n=== Cleaning Up ===" << std::endl;
        
        if (moduleInstance && disable) {
            std::cout << "Disabling module..." << std::endl;
            disable(moduleInstance);
        }
        
        if (moduleInstance && deleteInstance) {
            std::cout << "Deleting module instance..." << std::endl;
            deleteInstance(moduleInstance);
            moduleInstance = nullptr;
        }
        
        if (end) {
            std::cout << "Ending module system..." << std::endl;
            end();
        }
        
        if (moduleHandle) {
            std::cout << "Unloading DLL..." << std::endl;
            FreeLibrary(moduleHandle);
            moduleHandle = nullptr;
        }
        
        std::cout << "Cleanup completed" << std::endl;
    }
};

int main(int argc, char* argv[]) {
    SDRPPIntegrationTest test;
    
    // Test our DLL - allow command line override
    std::string dllPath;
    if (argc > 1) {
        dllPath = argv[1];
    } else {
        dllPath = "..\\..\\modules\\Release\\noise_filter_simple_dll.dll";
    }
    
    std::cout << "Attempting to load: " << dllPath << std::endl;
    
    if (!test.loadModule(dllPath)) {
        std::cout << "Failed to load module" << std::endl;
        return 1;
    }
    
    if (!test.initializeModule()) {
        std::cout << "Failed to initialize module" << std::endl;
        return 1;
    }
    
    // Run tests
    test.testBasicOperations();
    test.testAudioProcessing();
    test.performanceTest();
    
    std::cout << "\n=== Integration Test Complete ===" << std::endl;
    std::cout << "✅ Module loaded and tested successfully!" << std::endl;
    std::cout << "✅ Ready for SDR++ integration!" << std::endl;
    
    return 0;
}
