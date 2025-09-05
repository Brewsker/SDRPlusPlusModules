/**
 * @file NoiseFilter.cpp
 * @brief Implementation of the NoiseFilter class
 * @author Your Name
 * @date 2025
 */

#include "../include/NoiseFilter.h"
#include <cstring>
#include <cmath>
#include <algorithm>
#include <iostream> // Temporary replacement for spdlog

// Temporary logging macros (replace with spdlog when available)
#define spdlog_info(msg, ...) std::cout << "[INFO] " << msg << std::endl
#define spdlog_error(msg, ...) std::cerr << "[ERROR] " << msg << std::endl
#define spdlog_debug(msg, ...) std::cout << "[DEBUG] " << msg << std::endl

NoiseFilter::NoiseFilter() : Processor<dsp::complex_t, dsp::complex_t>(&input, &output) {
    processingBuffer = nullptr;
    magnitudeBuffer = nullptr;
    phaseBuffer = nullptr;
    adaptiveCoeffs = nullptr;
    delayLine = nullptr;
}

NoiseFilter::~NoiseFilter() {
    if (processingBuffer) delete[] processingBuffer;
    if (magnitudeBuffer) delete[] magnitudeBuffer;
    if (phaseBuffer) delete[] phaseBuffer;
    if (adaptiveCoeffs) delete[] adaptiveCoeffs;
    if (delayLine) delete[] delayLine;
}

bool NoiseFilter::init(double sampleRate) {
    this->sampleRate = sampleRate;
    
    try {
        // Allocate processing buffers
        processingBuffer = new dsp::complex_t[bufferSize];
        magnitudeBuffer = new float[bufferSize];
        phaseBuffer = new float[bufferSize];
        
        // Initialize adaptive filter components
        adaptiveCoeffs = new float[adaptiveLength];
        delayLine = new float[adaptiveLength];
        std::memset(adaptiveCoeffs, 0, adaptiveLength * sizeof(float));
        std::memset(delayLine, 0, adaptiveLength * sizeof(float));
        
        // TODO: Initialize noise blanker and band-pass filter when SDR++ DSP is available
        // noiseBlanker = std::make_unique<dsp::NoiseBlanker<dsp::complex_t>>();
        // noiseBlanker->init(nullptr, 5.0f, sampleRate / 1000.0f); // 5dB threshold, 1ms blanking
        
        // TODO: Initialize band-pass filter (example: 300Hz - 3000Hz for voice)
        // auto taps = dsp::taps::bandPass<float>(300.0f, 3000.0f, 4000.0f, sampleRate);
        // bandPassFilter = std::make_unique<dsp::filter::FIR<dsp::complex_t, float>>();
        // bandPassFilter->init(nullptr, taps);
        
        initialized = true;
        spdlog_info("NoiseFilter: Initialized successfully with sample rate " << sampleRate << " Hz");
        return true;
        
    } catch (const std::exception& e) {
        spdlog_error("NoiseFilter: Failed to initialize - " << e.what());
        return false;
    }
}

void NoiseFilter::setFilterType(FilterType type) {
    filterType = type;
    updateFilterParameters();
    spdlog_info("NoiseFilter: Set filter type to " << static_cast<int>(type));
}

void NoiseFilter::setThreshold(float threshold) {
    this->threshold = threshold;
    updateFilterParameters();
}

void NoiseFilter::setStrength(float strength) {
    this->strength = std::clamp(strength, 0.0f, 1.0f);
    updateFilterParameters();
}

void NoiseFilter::start() {
    if (!initialized) {
        spdlog_error("NoiseFilter: Cannot start - not initialized");
        return;
    }
    
    reset();
    Processor<dsp::complex_t, dsp::complex_t>::start();
    spdlog_info("NoiseFilter: Started processing");
}

void NoiseFilter::stop() {
    Processor<dsp::complex_t, dsp::complex_t>::stop();
    spdlog_info("NoiseFilter: Stopped processing");
}

void NoiseFilter::reset() {
    if (!initialized) return;
    
    // Reset noise floor estimation
    powerAccumulator = 0.0f;
    powerSampleCount = 0;
    noiseFloor = 0.0f;
    
    // Reset adaptive filter
    if (adaptiveCoeffs && delayLine) {
        std::memset(adaptiveCoeffs, 0, adaptiveLength * sizeof(float));
        std::memset(delayLine, 0, adaptiveLength * sizeof(float));
    }
    
    spdlog_debug("NoiseFilter: Reset filter state");
}

int NoiseFilter::process(int count) {
    if (!initialized || count <= 0) {
        return 0;
    }
    
    // Get input samples
    dsp::complex_t* inputSamples = input.readBuf;
    dsp::complex_t* outputSamples = output.writeBuf;
    
    if (!inputSamples || !outputSamples) {
        return 0; // Safety check
    }
    
    // Apply the selected filter type
    switch (filterType.load()) {
        case SPECTRAL_SUBTRACTION:
            applySpectralSubtraction(inputSamples, outputSamples, count);
            break;
            
        case ADAPTIVE_FILTER:
            applyAdaptiveFilter(inputSamples, outputSamples, count);
            break;
            
        case NOISE_BLANKER:
            applyNoiseBlanker(inputSamples, outputSamples, count);
            break;
            
        case FREQUENCY_DOMAIN:
            applyFrequencyDomainFilter(inputSamples, outputSamples, count);
            break;
            
        default:
            // Pass-through if unknown filter type
            std::memcpy(outputSamples, inputSamples, count * sizeof(dsp::complex_t));
            break;
    }
    
    // Update read/write pointers
    input.flush();
    if (!output.swap(count)) {
        return -1;
    }
    
    return count;
}

void NoiseFilter::applySpectralSubtraction(dsp::complex_t* input, dsp::complex_t* output, int count) {
    float currentThreshold = threshold.load();
    float currentStrength = strength.load();
    
    for (int i = 0; i < count; i++) {
        // Calculate signal power
        float signalPower = input[i].real() * input[i].real() + input[i].imag() * input[i].imag();
        float signalMagnitude = std::sqrt(signalPower);
        
        // Update noise floor estimation
        if (powerSampleCount < NOISE_ESTIMATION_SAMPLES) {
            powerAccumulator += signalPower;
            powerSampleCount++;
            if (powerSampleCount == NOISE_ESTIMATION_SAMPLES) {
                noiseFloor = powerAccumulator / NOISE_ESTIMATION_SAMPLES;
            }
        }
        
        // Apply spectral subtraction
        if (noiseFloor > 0.0f && signalMagnitude > 0.0f) {
            float noiseMagnitude = std::sqrt(noiseFloor);
            float cleanMagnitude = signalMagnitude - alpha * noiseMagnitude * currentStrength;
            
            // Apply spectral floor
            cleanMagnitude = std::max(cleanMagnitude, beta * signalMagnitude);
            
            // Preserve phase, modify magnitude
            float scale = cleanMagnitude / signalMagnitude;
            output[i] = dsp::complex_t(input[i].real() * scale, input[i].imag() * scale);
        } else {
            output[i] = input[i];
        }
    }
}

void NoiseFilter::applyAdaptiveFilter(dsp::complex_t* input, dsp::complex_t* output, int count) {
    float currentStrength = strength.load();
    
    for (int i = 0; i < count; i++) {
        // Convert complex to real for adaptive filter (process I and Q separately)
        float inputReal = input[i].real();
        float inputImag = input[i].imag();
        
        // Process real part
        float outputReal = 0.0f;
        for (int j = 0; j < adaptiveLength; j++) {
            outputReal += adaptiveCoeffs[j] * delayLine[j];
        }
        
        // Calculate error and update coefficients
        float error = inputReal - outputReal;
        for (int j = 0; j < adaptiveLength; j++) {
            adaptiveCoeffs[j] += mu * currentStrength * error * delayLine[j];
        }
        
        // Update delay line
        for (int j = adaptiveLength - 1; j > 0; j--) {
            delayLine[j] = delayLine[j - 1];
        }
        delayLine[0] = inputReal;
        
        // Simple pass-through for imaginary part (or apply similar processing)
        output[i] = dsp::complex_t(inputReal - outputReal * currentStrength, inputImag);
    }
}

void NoiseFilter::applyNoiseBlanker(dsp::complex_t* input, dsp::complex_t* output, int count) {
    float currentThreshold = threshold.load();
    float currentStrength = strength.load();
    
    // Simple threshold-based noise blanking implementation
    float thresholdLinear = std::pow(10.0f, currentThreshold / 20.0f);
    
    for (int i = 0; i < count; i++) {
        float magnitude = std::abs(input[i]);
        
        if (magnitude > thresholdLinear * currentStrength) {
            // Blank the sample (set to zero or attenuate)
            output[i] = input[i] * (1.0f - currentStrength);
        } else {
            output[i] = input[i];
        }
    }
    
    // TODO: Replace with actual SDR++ noise blanker when available
    // if (noiseBlanker) {
    //     float thresholdLinear = std::pow(10.0f, threshold.load() / 20.0f);
    //     noiseBlanker->setThreshold(thresholdLinear * strength.load());
    //     noiseBlanker->process(count, input, output);
    // }
}

void NoiseFilter::applyFrequencyDomainFilter(dsp::complex_t* input, dsp::complex_t* output, int count) {
    // Simple gain-based filtering (placeholder for proper frequency domain filtering)
    float gain = 1.0f - 0.5f * strength.load();
    
    for (int i = 0; i < count; i++) {
        output[i] = input[i] * gain;
    }
    
    // TODO: Replace with actual band-pass filter when SDR++ DSP is available
    // if (bandPassFilter) {
    //     bandPassFilter->process(count, input, output);
    //     
    //     float gain = 1.0f - 0.5f * strength.load();
    //     for (int i = 0; i < count; i++) {
    //         output[i] *= gain;
    //     }
    // }
}

void NoiseFilter::updateFilterParameters() {
    // Update internal filter parameters based on current settings
    float currentThreshold = threshold.load();
    float currentStrength = strength.load();
    
    // Update spectral subtraction parameters
    alpha = 1.0f + currentStrength; // Over-subtraction factor
    beta = 0.01f + 0.1f * currentStrength; // Spectral floor factor
    
    // Update adaptive filter step size
    mu = 0.0001f + 0.001f * currentStrength;
    
    spdlog_debug("NoiseFilter: Updated parameters - threshold: " << currentThreshold << " dB, strength: " << currentStrength);
}
