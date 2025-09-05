/**
 * @file PluginGUI.h
 * @brief Dear ImGui interface for the Noise Filter plugin
 * @author Your Name
 * @date 2025
 */

#pragma once

// For now, comment out ImGui until we have the dependencies
// #include <imgui.h>
#include <string>

// Forward declaration
class NoiseFilter;

/**
 * @brief GUI interface for the Noise Filter plugin
 * 
 * This class provides the Dear ImGui interface for controlling
 * the noise filter parameters and displaying status information.
 */
class PluginGUI {
public:
    /**
     * @brief Constructor
     * @param name Module instance name
     * @param noiseFilter Pointer to the noise filter instance
     */
    PluginGUI(const std::string& name, NoiseFilter* noiseFilter);

    /**
     * @brief Destructor
     */
    ~PluginGUI();

    /**
     * @brief Draw the GUI
     * Call this from the module's menuHandler()
     */
    void draw();

    /**
     * @brief Set the menu width
     * @param width Menu width in pixels
     */
    void setMenuWidth(float width) { menuWidth = width; }

    /**
     * @brief Register waterfall VFO for bandwidth control
     * @param vfo Pointer to VFO instance
     */
    void registerWaterfallVFO(void* vfo) { this->vfo = vfo; }

    /**
     * @brief Get current bandwidth setting
     * @return Bandwidth in Hz
     */
    double getBandwidth() const { return bandwidth; }

    /**
     * @brief Check if settings have changed since last call
     * @return true if settings changed
     */
    bool hasSettingsChanged();

    /**
     * @brief Get current filter type setting
     * @return Filter type index
     */
    int getFilterType() const { return filterType; }

    /**
     * @brief Get current threshold setting
     * @return Threshold in dB
     */
    float getThreshold() const { return threshold; }

    /**
     * @brief Get current strength setting
     * @return Strength (0.0 to 1.0)
     */
    float getStrength() const { return strength; }

private:
    /**
     * @brief Draw filter type selection
     */
    void drawFilterTypeControl();

    /**
     * @brief Draw threshold control
     */
    void drawThresholdControl();

    /**
     * @brief Draw strength control
     */
    void drawStrengthControl();

    /**
     * @brief Draw bandwidth control
     */
    void drawBandwidthControl();

    /**
     * @brief Draw status display
     */
    void drawStatusDisplay();

    /**
     * @brief Draw advanced settings
     */
    void drawAdvancedSettings();

    std::string moduleName;
    NoiseFilter* noiseFilter;
    void* vfo; // VFOManager::VFO pointer
    
    // GUI state
    float menuWidth{300.0f};
    bool settingsChanged{false};
    bool showAdvanced{false};
    
    // Filter parameters
    int filterType{0};
    float threshold{-60.0f};
    float strength{0.5f};
    double bandwidth{12000.0};
    
    // Previous values for change detection
    int lastFilterType{0};
    float lastThreshold{-60.0f};
    float lastStrength{0.5f};
    
    // Filter type names
    static constexpr const char* filterTypeNames[] = {
        "Spectral Subtraction",
        "Adaptive Filter", 
        "Noise Blanker",
        "Frequency Domain"
    };
    
    // Status information
    float signalLevel{0.0f};
    float noiseLevel{0.0f};
    float snrEstimate{0.0f};
};
