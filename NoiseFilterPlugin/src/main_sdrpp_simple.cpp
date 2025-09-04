/**
 * @file main_sdrpp_simple.cpp
 * @brief Simplified SDR++ Noise Filter Plugin for testing compilation
 * @author Your Name
 * @date 2025
 */

#define _USE_MATH_DEFINES
#include <cmath>
#include <string>
#include <memory>
#include "../include/NoiseFilter.h"
#include "gui/PluginGUI.h"

// Simple test class for standalone compilation
class SimpleNoiseFilterTest {
public:
    SimpleNoiseFilterTest() {
        noiseFilter = std::make_unique<NoiseFilter>();
        noiseFilter->init(48000.0);
        gui = std::make_unique<PluginGUI>("test", noiseFilter.get());
    }
    
    void test() {
        // Basic test of the noise filter functionality
        noiseFilter->setFilterType(NoiseFilter::SPECTRAL_SUBTRACTION);
        noiseFilter->setThreshold(-60.0f);
        noiseFilter->setStrength(0.5f);
        
        // Test with dummy data
        dsp::complex_t input[1024];
        dsp::complex_t output[1024];
        
        // Fill with test signal
        for (int i = 0; i < 1024; i++) {
            input[i] = dsp::complex_t(0.1f * std::cos(2.0f * M_PI * i / 100.0f), 
                                     0.1f * std::sin(2.0f * M_PI * i / 100.0f));
        }
        
        noiseFilter->process(input, output, 1024);
    }
    
private:
    std::unique_ptr<NoiseFilter> noiseFilter;
    std::unique_ptr<PluginGUI> gui;
};

// Test function for standalone compilation
int main() {
    SimpleNoiseFilterTest test;
    test.test();
    return 0;
}
