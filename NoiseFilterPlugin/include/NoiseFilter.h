/**
 * @file NoiseFilter.h
 * @brief Advanced noise filtering and removal DSP class
 * @author Your Name
 * @date 2025
 */

#pragma once

#include <dsp/processor.h>
#include <dsp/stream.h>
#include <dsp/types.h>
#include <dsp/filter/fir.h>
#include <dsp/taps/band_pass.h>
#include <dsp/noise_reduction/noise_blanker.h>
#include <dsp/math/conjugate.h>
#include <atomic>
#include <memory>

/**
 * @brief Advanced noise filtering processor for SDR signals
 * 
 * This class implements various noise reduction techniques including:
 * - Spectral subtraction
 * - Adaptive filtering
 * - Noise blanking
 * - Frequency domain filtering
 */
class NoiseFilter : public dsp::Processor<dsp::complex_t, dsp::complex_t> {
public:
    /**
     * @brief Noise filter types
     */
    enum FilterType {
        SPECTRAL_SUBTRACTION = 0,
        ADAPTIVE_FILTER = 1,
        NOISE_BLANKER = 2,
        FREQUENCY_DOMAIN = 3
    };

    /**
     * @brief Constructor
     */
    NoiseFilter();

    /**
     * @brief Destructor
     */
    ~NoiseFilter();

    /**
     * @brief Initialize the noise filter
     * @param sampleRate Sample rate in Hz
     * @return true if successful
     */
    bool init(double sampleRate);

    /**
     * @brief Set the filter type
     * @param type Filter type to use
     */
    void setFilterType(FilterType type);

    /**
     * @brief Set noise threshold
     * @param threshold Noise threshold in dB
     */
    void setThreshold(float threshold);

    /**
     * @brief Set filter strength/aggressiveness
     * @param strength Filter strength (0.0 to 1.0)
     */
    void setStrength(float strength);

    /**
     * @brief Get current filter type
     * @return Current filter type
     */
    FilterType getFilterType() const { return filterType; }

    /**
     * @brief Get current threshold
     * @return Current threshold in dB
     */
    float getThreshold() const { return threshold; }

    /**
     * @brief Get current strength
     * @return Current strength (0.0 to 1.0)
     */
    float getStrength() const { return strength; }

    /**
     * @brief Start processing
     */
    void start() override;

    /**
     * @brief Stop processing
     */
    void stop() override;

    /**
     * @brief Reset the filter state
     */
    void reset();

    // Input and output streams
    dsp::stream<dsp::complex_t> input;
    dsp::stream<dsp::complex_t> output;

private:
    /**
     * @brief Main processing function
     * @param count Number of samples to process
     * @return Number of samples processed
     */
    int process(int count) override;

    /**
     * @brief Apply spectral subtraction noise reduction
     * @param input Input samples
     * @param output Output samples
     * @param count Number of samples
     */
    void applySpectralSubtraction(dsp::complex_t* input, dsp::complex_t* output, int count);

    /**
     * @brief Apply adaptive noise filtering
     * @param input Input samples
     * @param output Output samples
     * @param count Number of samples
     */
    void applyAdaptiveFilter(dsp::complex_t* input, dsp::complex_t* output, int count);

    /**
     * @brief Apply noise blanking
     * @param input Input samples
     * @param output Output samples
     * @param count Number of samples
     */
    void applyNoiseBlanker(dsp::complex_t* input, dsp::complex_t* output, int count);

    /**
     * @brief Apply frequency domain filtering
     * @param input Input samples
     * @param output Output samples
     * @param count Number of samples
     */
    void applyFrequencyDomainFilter(dsp::complex_t* input, dsp::complex_t* output, int count);

    /**
     * @brief Update filter parameters when settings change
     */
    void updateFilterParameters();

    // Configuration parameters
    std::atomic<FilterType> filterType{SPECTRAL_SUBTRACTION};
    std::atomic<float> threshold{-60.0f};
    std::atomic<float> strength{0.5f};
    std::atomic<double> sampleRate{192000.0};

    // DSP components
    std::unique_ptr<dsp::NoiseBlanker<dsp::complex_t>> noiseBlanker;
    std::unique_ptr<dsp::filter::FIR<dsp::complex_t, float>> bandPassFilter;
    
    // Processing buffers
    dsp::complex_t* processingBuffer;
    float* magnitudeBuffer;
    float* phaseBuffer;
    
    // Filter state
    bool initialized{false};
    int bufferSize{1024};
    
    // Spectral subtraction parameters
    float noiseFloor{0.0f};
    float alpha{2.0f};  // Over-subtraction factor
    float beta{0.01f};  // Spectral floor factor
    
    // Adaptive filter parameters
    float* adaptiveCoeffs;
    float* delayLine;
    int adaptiveLength{32};
    float mu{0.001f};  // Adaptation step size
    
    // Statistics for noise estimation
    float powerAccumulator{0.0f};
    int powerSampleCount{0};
    static constexpr int NOISE_ESTIMATION_SAMPLES = 1000;
};
