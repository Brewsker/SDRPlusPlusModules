/**
 * @file NoiseFilter.cpp
 * @brief Implementation of traditional noise filtering algorithms
 * @author Your Name
 * @date 2025
 */

#include "../../include/NoiseFilter.h"
#include <algorithm>
#include <cmath>
#include <random>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

NoiseFilter::NoiseFilter() {
    // Initialize arrays with default values - no resize needed for std::array
    m_processingBuffer.fill(dsp::complex_t(0.0f, 0.0f));
    m_noiseFloor.fill(0.1f);
    m_signalBuffer.fill(dsp::complex_t(0.0f, 0.0f));
    m_delayLine.fill(dsp::complex_t(0.0f, 0.0f));
    m_adaptiveWeights.fill(dsp::complex_t(0.0f, 0.0f));
    
    // Initialize filter state
    m_noiseVariance = 0.1f;
    m_signalVariance = 1.0f;
    m_adaptationCount = 0;
}

NoiseFilter::~NoiseFilter() {
    // Cleanup handled by automatic destructors
}

bool NoiseFilter::init(double sampleRate) {
    setSampleRate(sampleRate);
    reset();
    m_initialized = true;
    return true;
}

void NoiseFilter::setSampleRate(double sampleRate) {
    m_sampleRate = sampleRate;
    
    // Reinitialize any sample-rate dependent processing
    reset();
}

void NoiseFilter::setFilterType(FilterType type) {
    m_filterType = type;
    reset(); // Reset filter state when type changes
}

void NoiseFilter::setThreshold(float threshold) {
    m_threshold = std::clamp(threshold, 0.001f, 1.0f);
}

void NoiseFilter::setStrength(float strength) {
    m_strength = std::clamp(strength, 0.0f, 1.0f);
}

void NoiseFilter::setBandwidth(float bandwidth) {
    m_bandwidth = bandwidth;
}

void NoiseFilter::setEnabled(bool enabled) {
    m_enabled = enabled;
    if (!enabled) {
        reset(); // Clear state when disabled
    }
}

void NoiseFilter::process(const dsp::complex_t* input, dsp::complex_t* output, int count) {
    if (!m_enabled || count <= 0) {
        // Pass through if disabled
        std::copy(input, input + count, output);
        return;
    }
    
    // Ensure we don't exceed buffer size
    count = std::min(count, MAX_BUFFER_SIZE);
    
    // Update noise estimation
    updateNoiseEstimate(input, count);
    
    // Process based on filter type
    float threshold = m_threshold;
    float strength = m_strength;
    
    switch (m_filterType) {
        case FilterType::SPECTRAL_SUBTRACTION:
            processSpectralSubtraction(input, output, count, threshold, strength);
            break;
        case FilterType::ADAPTIVE_FILTER:
            processAdaptiveFilter(input, output, count, strength);
            break;
        case FilterType::NOISE_BLANKER:
            processNoiseBlanker(input, output, count, threshold, strength);
            break;
        case FilterType::FREQUENCY_DOMAIN:
            processFrequencyDomain(input, output, count, threshold, strength);
            break;
        default:
            processSpectralSubtraction(input, output, count, threshold, strength);
            break;
    }
}

void NoiseFilter::processSpectralSubtraction(const dsp::complex_t* input, dsp::complex_t* output, int count, float threshold, float strength) {
    for (int i = 0; i < count; ++i) {
        float magnitude = std::abs(input[i]);
        float phase = std::arg(input[i]);
        
        // Estimate local noise floor
        float localNoiseFloor = m_noiseFloor[i % NOISE_ESTIMATION_LENGTH];
        
        // Calculate spectral subtraction factor
        float snr = magnitude / (localNoiseFloor + 1e-10f);
        float suppressionFactor;
        
        if (snr > threshold) {
            // Signal present - reduce suppression
            suppressionFactor = 1.0f - (strength * localNoiseFloor / magnitude);
            suppressionFactor = std::clamp(suppressionFactor, 0.1f, 1.0f);
        } else {
            // Likely noise - increase suppression
            suppressionFactor = 0.1f + 0.1f * snr / threshold;
        }
        
        // Apply suppression
        float newMagnitude = magnitude * suppressionFactor;
        output[i] = std::polar(newMagnitude, phase);
    }
}

void NoiseFilter::processAdaptiveFilter(const dsp::complex_t* input, dsp::complex_t* output, int count, float strength) {
    float stepSize = 0.01f * strength; // Adaptive step size
    
    for (int i = 0; i < count; ++i) {
        // Shift delay line
        for (int j = m_delayLine.size() - 1; j > 0; --j) {
            m_delayLine[j] = m_delayLine[j - 1];
        }
        m_delayLine[0] = input[i];
        
        // Calculate adaptive filter output
        dsp::complex_t filterOutput(0, 0);
        for (size_t j = 0; j < m_adaptiveWeights.size() && j < m_delayLine.size(); ++j) {
            filterOutput += m_delayLine[j] * m_adaptiveWeights[j];
        }
        
        // Calculate error
        dsp::complex_t error = input[i] - filterOutput;
        float errorMagnitude = std::abs(error);
        
        // Update weights using LMS algorithm
        for (size_t j = 0; j < m_adaptiveWeights.size() && j < m_delayLine.size(); ++j) {
            // Complex LMS update
            dsp::complex_t weightUpdate = stepSize * std::conj(m_delayLine[j]) * error;
            m_adaptiveWeights[j] += weightUpdate;
            
            // Clamp the magnitude of complex weights
            float magnitude = std::abs(m_adaptiveWeights[j]);
            if (magnitude > 1.0f) {
                m_adaptiveWeights[j] /= magnitude;
            }
        }
        
        // Output the processed signal
        output[i] = error * (1.0f - strength) + input[i] * strength;
    }
}

void NoiseFilter::processNoiseBlanker(const dsp::complex_t* input, dsp::complex_t* output, int count, float threshold, float strength) {
    float scaledThreshold = threshold * 10.0f; // Scale for impulse detection
    
    // Simple impulse noise blanker
    for (int i = 0; i < count; ++i) {
        float magnitude = std::abs(input[i]);
        float avgMagnitude = 0.0f;
        
        // Calculate local average (simple moving average)
        int windowSize = std::min(16, count);
        int start = std::max(0, i - windowSize/2);
        int end = std::min(count, i + windowSize/2);
        
        for (int j = start; j < end; ++j) {
            avgMagnitude += std::abs(input[j]);
        }
        avgMagnitude /= (end - start);
        
        // Detect impulse noise
        if (magnitude > avgMagnitude * scaledThreshold) {
            // Impulse detected - blank it
            if (i > 0 && i < count - 1) {
                // Interpolate between neighbors
                output[i] = (input[i-1] + input[i+1]) * 0.5f * (1.0f - strength);
            } else {
                output[i] = input[i] * (1.0f - strength);
            }
        } else {
            // Normal signal - pass through
            output[i] = input[i];
        }
    }
}

void NoiseFilter::processFrequencyDomain(const dsp::complex_t* input, dsp::complex_t* output, int count, float threshold, float strength) {
    // Simple frequency domain filtering
    // This is a placeholder - in a real implementation, you'd use proper FFT
    
    // For now, implement as a simple high-pass characteristic
    for (int i = 0; i < count; ++i) {
        dsp::complex_t current = input[i];
        
        // Simple differentiation for high-pass effect
        if (i > 0) {
            dsp::complex_t derivative = current - input[i-1];
            float derivMag = std::abs(derivative);
            float inputMag = std::abs(current);
            
            if (derivMag > threshold * inputMag) {
                // High frequency content - preserve
                output[i] = current;
            } else {
                // Low frequency (potentially noise) - attenuate
                output[i] = current * (1.0f - strength * 0.5f);
            }
        } else {
            output[i] = current;
        }
    }
}

void NoiseFilter::updateNoiseEstimate(const dsp::complex_t* input, int count) {
    // Update noise floor estimate using minimum statistics
    for (int i = 0; i < count; ++i) {
        float magnitude = std::abs(input[i]);
        int index = (m_adaptationCount + i) % NOISE_ESTIMATION_LENGTH;
        
        // Use exponential moving average for noise floor tracking
        float alpha = 0.01f; // Slow adaptation
        m_noiseFloor[index] = m_noiseFloor[index] * (1.0f - alpha) + magnitude * alpha;
        
        // Keep noise floor reasonable
        m_noiseFloor[index] = std::clamp(m_noiseFloor[index], 0.001f, 1.0f);
    }
    
    m_adaptationCount += count;
}

void NoiseFilter::reset() {
    // Reset all filter state
    std::fill(m_noiseFloor.begin(), m_noiseFloor.end(), 0.1f);
    std::fill(m_delayLine.begin(), m_delayLine.end(), dsp::complex_t(0.0f, 0.0f));
    std::fill(m_adaptiveWeights.begin(), m_adaptiveWeights.end(), dsp::complex_t(0.1f, 0.0f));
    
    m_noiseVariance = 0.1f;
    m_signalVariance = 1.0f;
    m_adaptationCount = 0;
}
