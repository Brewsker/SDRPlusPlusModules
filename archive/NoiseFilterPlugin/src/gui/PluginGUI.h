/**
 * @file PluginGUI.h
 * @brief Minimal GUI interface for the Noise Filter plugin (no external dependencies)
 * @author Your Name
 * @date 2025
 */

#pragma once

#include <string>

// Forward declaration
class NoiseFilter;

/**
 * @brief Minimal GUI interface for the Noise Filter plugin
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
     * @brief Set the VFO (placeholder)
     */
    void setVFO(void* vfo);

    /**
     * @brief Check if VFO is valid (placeholder)
     */
    bool isVFOValid() const;

    /**
     * @brief Update GUI from filter state
     */
    void updateFromFilter();

    /**
     * @brief Draw the GUI (placeholder for now)
     */
    void draw();

    /**
     * @brief Draw filter type control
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
     * @brief Check if settings have changed since last call
     */
    bool hasSettingsChanged();

    /**
     * @brief Get current filter type
     */
    int getFilterType() const;

    /**
     * @brief Get current threshold
     */
    float getThreshold() const;

    /**
     * @brief Get current strength
     */
    float getStrength() const;

    /**
     * @brief Set filter type
     */
    void setFilterType(int type);

    /**
     * @brief Set threshold
     */
    void setThreshold(float thresh);

    /**
     * @brief Set strength
     */
    void setStrength(float str);

private:
    std::string moduleName;
    NoiseFilter* noiseFilter;
    void* vfo = nullptr;
    
    // Basic state variables
    int filterType = 0;
    float threshold = 0.1f;
    float strength = 0.5f;
    
    // Last values for change detection
    int lastFilterType = 0;
    float lastThreshold = 0.1f;
    float lastStrength = 0.5f;
};
