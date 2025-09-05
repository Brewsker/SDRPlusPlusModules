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
     * @brief Draw the GUI (placeholder for now)
     */
    void draw();

private:
    std::string moduleName;
    NoiseFilter* noiseFilter;
    
    // Basic state variables
    int filterType = 0;
    float threshold = 0.1f;
    float strength = 0.5f;
    
    // Last values for change detection
    int lastFilterType = 0;
    float lastThreshold = 0.1f;
    float lastStrength = 0.5f;
};
