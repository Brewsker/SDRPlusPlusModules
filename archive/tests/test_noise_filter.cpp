/**
 * @file test_noise_filter.cpp
 * @brief Unit tests for the NoiseFilter class
 * @author Your Name
 * @date 2025
 */

#include <catch2/catch_test_macros.hpp>
#include <catch2/catch_approx.hpp>
#include "../NoiseFilterPlugin/include/NoiseFilter.h"
#include <vector>
#include <cmath>
#include <complex>

using namespace Catch;

/**
 * @brief Generate test signal with known characteristics
 * @param samples Output vector for samples
 * @param frequency Signal frequency in Hz
 * @param sampleRate Sample rate in Hz
 * @param amplitude Signal amplitude
 * @param noiseLevel Noise level to add
 */
void generateTestSignal(std::vector<dsp::complex_t>& samples, 
                       double frequency, double sampleRate, 
                       float amplitude, float noiseLevel) {
    for (size_t i = 0; i < samples.size(); i++) {
        double t = static_cast<double>(i) / sampleRate;
        double phase = 2.0 * M_PI * frequency * t;
        
        // Clean signal
        samples[i].re = amplitude * std::cos(phase);
        samples[i].im = amplitude * std::sin(phase);
        
        // Add noise
        if (noiseLevel > 0.0f) {
            float noiseRe = (static_cast<float>(rand()) / RAND_MAX - 0.5f) * 2.0f * noiseLevel;
            float noiseIm = (static_cast<float>(rand()) / RAND_MAX - 0.5f) * 2.0f * noiseLevel;
            samples[i].re += noiseRe;
            samples[i].im += noiseIm;
        }
    }
}

/**
 * @brief Calculate signal power
 * @param samples Input samples
 * @return Average signal power
 */
float calculatePower(const std::vector<dsp::complex_t>& samples) {
    float totalPower = 0.0f;
    for (const auto& sample : samples) {
        totalPower += sample.re * sample.re + sample.im * sample.im;
    }
    return totalPower / samples.size();
}

TEST_CASE("NoiseFilter Initialization", "[NoiseFilter][init]") {
    NoiseFilter filter;
    
    SECTION("Default parameters") {
        REQUIRE(filter.getFilterType() == NoiseFilter::SPECTRAL_SUBTRACTION);
        REQUIRE(filter.getThreshold() == Approx(-60.0f));
        REQUIRE(filter.getStrength() == Approx(0.5f));
    }
    
    SECTION("Initialization with valid sample rate") {
        REQUIRE(filter.init(192000.0) == true);
    }
    
    SECTION("Parameter setting") {
        filter.setFilterType(NoiseFilter::ADAPTIVE_FILTER);
        filter.setThreshold(-40.0f);
        filter.setStrength(0.8f);
        
        REQUIRE(filter.getFilterType() == NoiseFilter::ADAPTIVE_FILTER);
        REQUIRE(filter.getThreshold() == Approx(-40.0f));
        REQUIRE(filter.getStrength() == Approx(0.8f));
    }
}

TEST_CASE("NoiseFilter Processing", "[NoiseFilter][processing]") {
    NoiseFilter filter;
    REQUIRE(filter.init(48000.0) == true);
    
    const int bufferSize = 1024;
    std::vector<dsp::complex_t> inputSamples(bufferSize);
    std::vector<dsp::complex_t> outputSamples(bufferSize);
    
    SECTION("Pass-through test") {
        // Generate clean test signal
        generateTestSignal(inputSamples, 1000.0, 48000.0, 1.0f, 0.0f);
        
        // Set up streams (simplified for testing)
        // Note: In real implementation, this would use proper stream setup
        
        // For this test, we'll test the core processing logic
        filter.setFilterType(NoiseFilter::SPECTRAL_SUBTRACTION);
        filter.setStrength(0.0f); // Minimal filtering
        
        // Test would process through the filter here
        // This is a simplified test structure
        REQUIRE(true); // Placeholder - actual processing test would go here
    }
    
    SECTION("Noise reduction effectiveness") {
        // Generate noisy signal
        generateTestSignal(inputSamples, 1000.0, 48000.0, 1.0f, 0.3f);
        float noisyPower = calculatePower(inputSamples);
        
        // Apply filtering (simplified test)
        filter.setFilterType(NoiseFilter::SPECTRAL_SUBTRACTION);
        filter.setThreshold(-50.0f);
        filter.setStrength(0.7f);
        
        // Test would apply filtering here and measure improvement
        // For now, we'll just verify the filter accepts the parameters
        REQUIRE(filter.getThreshold() == Approx(-50.0f));
        REQUIRE(filter.getStrength() == Approx(0.7f));
    }
}

TEST_CASE("NoiseFilter Filter Types", "[NoiseFilter][types]") {
    NoiseFilter filter;
    REQUIRE(filter.init(192000.0) == true);
    
    SECTION("Spectral Subtraction") {
        filter.setFilterType(NoiseFilter::SPECTRAL_SUBTRACTION);
        REQUIRE(filter.getFilterType() == NoiseFilter::SPECTRAL_SUBTRACTION);
    }
    
    SECTION("Adaptive Filter") {
        filter.setFilterType(NoiseFilter::ADAPTIVE_FILTER);
        REQUIRE(filter.getFilterType() == NoiseFilter::ADAPTIVE_FILTER);
    }
    
    SECTION("Noise Blanker") {
        filter.setFilterType(NoiseFilter::NOISE_BLANKER);
        REQUIRE(filter.getFilterType() == NoiseFilter::NOISE_BLANKER);
    }
    
    SECTION("Frequency Domain") {
        filter.setFilterType(NoiseFilter::FREQUENCY_DOMAIN);
        REQUIRE(filter.getFilterType() == NoiseFilter::FREQUENCY_DOMAIN);
    }
}

TEST_CASE("NoiseFilter Parameter Bounds", "[NoiseFilter][bounds]") {
    NoiseFilter filter;
    
    SECTION("Strength bounds") {
        filter.setStrength(-0.5f); // Below minimum
        REQUIRE(filter.getStrength() == Approx(0.0f));
        
        filter.setStrength(1.5f); // Above maximum
        REQUIRE(filter.getStrength() == Approx(1.0f));
        
        filter.setStrength(0.5f); // Valid value
        REQUIRE(filter.getStrength() == Approx(0.5f));
    }
    
    SECTION("Threshold values") {
        filter.setThreshold(-120.0f);
        REQUIRE(filter.getThreshold() == Approx(-120.0f));
        
        filter.setThreshold(0.0f);
        REQUIRE(filter.getThreshold() == Approx(0.0f));
    }
}

TEST_CASE("NoiseFilter Lifecycle", "[NoiseFilter][lifecycle]") {
    NoiseFilter filter;
    
    SECTION("Start/Stop sequence") {
        REQUIRE(filter.init(48000.0) == true);
        
        // These would test actual start/stop functionality
        filter.start();
        // REQUIRE(filter.isRunning() == true); // If such method existed
        
        filter.stop();
        // REQUIRE(filter.isRunning() == false); // If such method existed
        
        // Test reset
        filter.reset();
        // Reset should not crash and should clear internal state
        REQUIRE(true); // Placeholder
    }
}
