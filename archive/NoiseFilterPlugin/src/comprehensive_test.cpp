/**
 * @file comprehensive_test.cpp
 * @brief Comprehensive test suite for the Noise Filter
 * @author Your Name
 * @date 2025
 */

#define _USE_MATH_DEFINES
#include <cmath>
#include <iostream>
#include <iomanip>
#include <fstream>
#include <vector>
#include <string>
#include <memory>
#include <chrono>
#include <random>
#include "../include/NoiseFilter.h"

class NoiseFilterTester {
public:
    NoiseFilterTester() {
        filter = std::make_unique<NoiseFilter>();
        filter->init(48000.0);
        
        // Initialize random number generator
        rng.seed(std::chrono::steady_clock::now().time_since_epoch().count());
    }
    
    void runAllTests() {
        std::cout << "=== Comprehensive Noise Filter Test Suite ===" << std::endl;
        std::cout << "Sample Rate: 48000 Hz" << std::endl;
        std::cout << "Buffer Size: 1024 samples" << std::endl << std::endl;
        
        // Test different signal types with all filter types
        testSineWaveWithNoise();
        testImpulseNoise();
        testWhiteNoise();
        testComplexSignal();
        
        // Performance tests
        performanceTest();
        
        std::cout << "\n=== Test Suite Complete ===" << std::endl;
    }
    
private:
    std::unique_ptr<NoiseFilter> filter;
    std::mt19937 rng;
    static constexpr int BUFFER_SIZE = 1024;
    
    // Generate test signals
    void generateSineWave(dsp::complex_t* buffer, int size, float frequency, float amplitude) {
        for (int i = 0; i < size; i++) {
            float phase = 2.0f * M_PI * frequency * i / 48000.0f;
            buffer[i] = dsp::complex_t(amplitude * std::cos(phase), amplitude * std::sin(phase));
        }
    }
    
    void addWhiteNoise(dsp::complex_t* buffer, int size, float noiseLevel) {
        std::normal_distribution<float> dist(0.0f, noiseLevel);
        for (int i = 0; i < size; i++) {
            float noiseReal = dist(rng);
            float noiseImag = dist(rng);
            buffer[i] += dsp::complex_t(noiseReal, noiseImag);
        }
    }
    
    void addImpulseNoise(dsp::complex_t* buffer, int size, float impulseLevel, float probability) {
        std::uniform_real_distribution<float> probDist(0.0f, 1.0f);
        std::uniform_real_distribution<float> impulseDist(-impulseLevel, impulseLevel);
        
        for (int i = 0; i < size; i++) {
            if (probDist(rng) < probability) {
                float impulseReal = impulseDist(rng);
                float impulseImag = impulseDist(rng);
                buffer[i] += dsp::complex_t(impulseReal, impulseImag);
            }
        }
    }
    
    // Calculate metrics
    float calculateSNR(const dsp::complex_t* signal, const dsp::complex_t* noise, int size) {
        float signalPower = 0.0f;
        float noisePower = 0.0f;
        
        for (int i = 0; i < size; i++) {
            signalPower += std::norm(signal[i]);
            noisePower += std::norm(noise[i]);
        }
        
        if (noisePower == 0.0f) return 100.0f; // Perfect signal
        return 10.0f * std::log10(signalPower / noisePower);
    }
    
    float calculateRMS(const dsp::complex_t* buffer, int size) {
        float sum = 0.0f;
        for (int i = 0; i < size; i++) {
            sum += std::norm(buffer[i]);
        }
        return std::sqrt(sum / size);
    }
    
    void printTestHeader(const std::string& testName) {
        std::cout << "\n" << std::string(50, '=') << std::endl;
        std::cout << testName << std::endl;
        std::cout << std::string(50, '=') << std::endl;
    }
    
    void testFilterType(NoiseFilter::FilterType filterType, const std::string& filterName,
                       const dsp::complex_t* input, int size) {
        dsp::complex_t output[BUFFER_SIZE];
        
        // Configure filter
        filter->setFilterType(filterType);
        filter->setThreshold(0.1f);
        filter->setStrength(0.7f);
        
        // Process signal
        auto start = std::chrono::high_resolution_clock::now();
        filter->process(input, output, size);
        auto end = std::chrono::high_resolution_clock::now();
        
        auto duration = std::chrono::duration_cast<std::chrono::microseconds>(end - start);
        
        // Calculate metrics
        float inputRMS = calculateRMS(input, size);
        float outputRMS = calculateRMS(output, size);
        float reductionDB = 20.0f * std::log10(outputRMS / inputRMS);
        
        std::cout << std::fixed << std::setprecision(3);
        std::cout << filterName << ":" << std::endl;
        std::cout << "  Input RMS:  " << inputRMS << std::endl;
        std::cout << "  Output RMS: " << outputRMS << std::endl;
        std::cout << "  Reduction:  " << reductionDB << " dB" << std::endl;
        std::cout << "  Time:       " << duration.count() << " μs" << std::endl;
    }
    
    void testSineWaveWithNoise() {
        printTestHeader("Test 1: 1 kHz Sine Wave + White Noise");
        
        dsp::complex_t signal[BUFFER_SIZE];
        dsp::complex_t noisySignal[BUFFER_SIZE];
        
        // Generate clean sine wave
        generateSineWave(signal, BUFFER_SIZE, 1000.0f, 0.5f);
        
        // Copy and add noise
        std::copy(signal, signal + BUFFER_SIZE, noisySignal);
        addWhiteNoise(noisySignal, BUFFER_SIZE, 0.2f);
        
        float originalSNR = calculateSNR(signal, noisySignal, BUFFER_SIZE);
        std::cout << "Original SNR: " << originalSNR << " dB" << std::endl;
        
        // Test all filter types
        testFilterType(NoiseFilter::SPECTRAL_SUBTRACTION, "Spectral Subtraction", noisySignal, BUFFER_SIZE);
        testFilterType(NoiseFilter::ADAPTIVE_FILTER, "Adaptive Filter", noisySignal, BUFFER_SIZE);
        testFilterType(NoiseFilter::NOISE_BLANKER, "Noise Blanker", noisySignal, BUFFER_SIZE);
        testFilterType(NoiseFilter::FREQUENCY_DOMAIN, "Frequency Domain", noisySignal, BUFFER_SIZE);
    }
    
    void testImpulseNoise() {
        printTestHeader("Test 2: Clean Signal + Impulse Noise");
        
        dsp::complex_t signal[BUFFER_SIZE];
        
        // Generate clean signal (mix of frequencies)
        generateSineWave(signal, BUFFER_SIZE, 1000.0f, 0.3f);
        
        // Add another frequency component
        dsp::complex_t temp[BUFFER_SIZE];
        generateSineWave(temp, BUFFER_SIZE, 2500.0f, 0.2f);
        for (int i = 0; i < BUFFER_SIZE; i++) {
            signal[i] += temp[i];
        }
        
        // Add impulse noise
        addImpulseNoise(signal, BUFFER_SIZE, 2.0f, 0.05f); // 5% probability, high amplitude
        
        std::cout << "Signal: 1 kHz + 2.5 kHz tones with 5% impulse noise" << std::endl;
        
        // Test filters (noise blanker should perform best)
        testFilterType(NoiseFilter::SPECTRAL_SUBTRACTION, "Spectral Subtraction", signal, BUFFER_SIZE);
        testFilterType(NoiseFilter::ADAPTIVE_FILTER, "Adaptive Filter", signal, BUFFER_SIZE);
        testFilterType(NoiseFilter::NOISE_BLANKER, "Noise Blanker", signal, BUFFER_SIZE);
        testFilterType(NoiseFilter::FREQUENCY_DOMAIN, "Frequency Domain", signal, BUFFER_SIZE);
    }
    
    void testWhiteNoise() {
        printTestHeader("Test 3: Pure White Noise");
        
        dsp::complex_t noise[BUFFER_SIZE];
        
        // Generate pure white noise
        std::fill(noise, noise + BUFFER_SIZE, dsp::complex_t(0.0f, 0.0f));
        addWhiteNoise(noise, BUFFER_SIZE, 0.5f);
        
        std::cout << "Pure white noise test (should show filter characteristics)" << std::endl;
        
        testFilterType(NoiseFilter::SPECTRAL_SUBTRACTION, "Spectral Subtraction", noise, BUFFER_SIZE);
        testFilterType(NoiseFilter::ADAPTIVE_FILTER, "Adaptive Filter", noise, BUFFER_SIZE);
        testFilterType(NoiseFilter::NOISE_BLANKER, "Noise Blanker", noise, BUFFER_SIZE);
        testFilterType(NoiseFilter::FREQUENCY_DOMAIN, "Frequency Domain", noise, BUFFER_SIZE);
    }
    
    void testComplexSignal() {
        printTestHeader("Test 4: Complex Modulated Signal + Mixed Noise");
        
        dsp::complex_t signal[BUFFER_SIZE];
        
        // Generate AM modulated signal
        for (int i = 0; i < BUFFER_SIZE; i++) {
            float t = i / 48000.0f;
            float carrier = std::cos(2.0f * M_PI * 5000.0f * t); // 5 kHz carrier
            float modulation = 1.0f + 0.5f * std::cos(2.0f * M_PI * 100.0f * t); // 100 Hz modulation
            float amplitude = 0.4f * carrier * modulation;
            
            signal[i] = dsp::complex_t(amplitude, amplitude * 0.1f); // Slight phase component
        }
        
        // Add mixed noise
        addWhiteNoise(signal, BUFFER_SIZE, 0.15f);
        addImpulseNoise(signal, BUFFER_SIZE, 1.0f, 0.02f);
        
        std::cout << "AM signal (5 kHz carrier, 100 Hz mod) + mixed noise" << std::endl;
        
        testFilterType(NoiseFilter::SPECTRAL_SUBTRACTION, "Spectral Subtraction", signal, BUFFER_SIZE);
        testFilterType(NoiseFilter::ADAPTIVE_FILTER, "Adaptive Filter", signal, BUFFER_SIZE);
        testFilterType(NoiseFilter::NOISE_BLANKER, "Noise Blanker", signal, BUFFER_SIZE);
        testFilterType(NoiseFilter::FREQUENCY_DOMAIN, "Frequency Domain", signal, BUFFER_SIZE);
    }
    
    void performanceTest() {
        printTestHeader("Performance Test: Processing Speed");
        
        dsp::complex_t input[BUFFER_SIZE];
        dsp::complex_t output[BUFFER_SIZE];
        
        // Generate test signal
        generateSineWave(input, BUFFER_SIZE, 1000.0f, 0.5f);
        addWhiteNoise(input, BUFFER_SIZE, 0.2f);
        
        const int iterations = 1000;
        
        for (int filterType = 0; filterType < 4; filterType++) {
            filter->setFilterType(static_cast<NoiseFilter::FilterType>(filterType));
            
            auto start = std::chrono::high_resolution_clock::now();
            
            for (int i = 0; i < iterations; i++) {
                filter->process(input, output, BUFFER_SIZE);
            }
            
            auto end = std::chrono::high_resolution_clock::now();
            auto duration = std::chrono::duration_cast<std::chrono::microseconds>(end - start);
            
            const char* filterNames[] = {"Spectral Sub", "Adaptive", "Noise Blanker", "Freq Domain"};
            float avgTime = duration.count() / (float)iterations;
            float realTimeRatio = (BUFFER_SIZE / 48000.0f * 1000000.0f) / avgTime;
            
            std::cout << std::fixed << std::setprecision(2);
            std::cout << filterNames[filterType] << ": " 
                      << avgTime << " μs/buffer, "
                      << realTimeRatio << "x real-time" << std::endl;
        }
    }
};

int main() {
    try {
        NoiseFilterTester tester;
        tester.runAllTests();
        
        std::cout << "\nAll tests completed successfully!" << std::endl;
        return 0;
    } catch (const std::exception& e) {
        std::cerr << "Test failed with error: " << e.what() << std::endl;
        return 1;
    }
}
