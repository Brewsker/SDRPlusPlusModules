/**
 * @file PluginGUI.cpp
 * @brief Implementation of the PluginGUI class
 * @author Your Name
 * @date 2025
 */

#include "PluginGUI.h"
#include "../../include/NoiseFilter.h"
// Comment out SDR++ and ImGui dependencies for now
// #include <gui/widgets/waterfall.h>
// #include <signal_path/vfo_manager.h>
// #include <imgui_internal.h>
// #include <spdlog/spdlog.h>

PluginGUI::PluginGUI(const std::string& name, NoiseFilter* noiseFilter) 
    : moduleName(name), noiseFilter(noiseFilter), vfo(nullptr) {
    
    if (noiseFilter) {
        filterType = static_cast<int>(noiseFilter->getFilterType());
        threshold = noiseFilter->getThreshold();
        strength = noiseFilter->getStrength();
        
        // Initialize last values
        lastFilterType = filterType;
        lastThreshold = threshold;
        lastStrength = strength;
    }
    
    spdlog::debug("PluginGUI: Initialized for module '{}'", name);
}

PluginGUI::~PluginGUI() {
    spdlog::debug("PluginGUI: Destroyed for module '{}'", moduleName);
}

void PluginGUI::draw() {
    // Main controls section
    if (ImGui::CollapsingHeader("Noise Filter Controls", ImGuiTreeNodeFlags_DefaultOpen)) {
        drawFilterTypeControl();
        drawThresholdControl();
        drawStrengthControl();
        drawBandwidthControl();
    }
    
    // Status display
    if (ImGui::CollapsingHeader("Status", ImGuiTreeNodeFlags_DefaultOpen)) {
        drawStatusDisplay();
    }
    
    // Advanced settings (collapsible)
    if (ImGui::CollapsingHeader("Advanced Settings")) {
        drawAdvancedSettings();
    }
    
    // Check for setting changes
    settingsChanged = (filterType != lastFilterType) || 
                     (threshold != lastThreshold) || 
                     (strength != lastStrength);
    
    if (settingsChanged && noiseFilter) {
        // Apply settings to noise filter
        noiseFilter->setFilterType(static_cast<NoiseFilter::FilterType>(filterType));
        noiseFilter->setThreshold(threshold);
        noiseFilter->setStrength(strength);
        
        // Update last values
        lastFilterType = filterType;
        lastThreshold = threshold;
        lastStrength = strength;
        
        spdlog::debug("PluginGUI: Applied settings - Type: {}, Threshold: {:.1f} dB, Strength: {:.2f}", 
                      filterType, threshold, strength);
    }
}

bool PluginGUI::hasSettingsChanged() {
    bool changed = settingsChanged;
    settingsChanged = false; // Reset flag
    return changed;
}

void PluginGUI::drawFilterTypeControl() {
    ImGui::Text("Filter Type:");
    ImGui::SetNextItemWidth(menuWidth - 20);
    
    if (ImGui::Combo("##filter_type", &filterType, filterTypeNames, 4)) {
        spdlog::info("PluginGUI: Filter type changed to {}", filterTypeNames[filterType]);
    }
    
    // Show description for selected filter type
    ImGui::TextWrapped("Info: %s", getFilterDescription(filterType));
}

void PluginGUI::drawThresholdControl() {
    ImGui::Text("Noise Threshold:");
    ImGui::SetNextItemWidth(menuWidth - 20);
    
    if (ImGui::SliderFloat("##threshold", &threshold, -100.0f, -10.0f, "%.1f dB")) {
        // Threshold changed
    }
    
    if (ImGui::IsItemHovered()) {
        ImGui::SetTooltip("Noise threshold level in dB\nLower values = more aggressive filtering");
    }
}

void PluginGUI::drawStrengthControl() {
    ImGui::Text("Filter Strength:");
    ImGui::SetNextItemWidth(menuWidth - 20);
    
    if (ImGui::SliderFloat("##strength", &strength, 0.0f, 1.0f, "%.2f")) {
        // Strength changed
    }
    
    if (ImGui::IsItemHovered()) {
        ImGui::SetTooltip("Filter aggressiveness\n0.0 = Light filtering\n1.0 = Maximum filtering");
    }
}

void PluginGUI::drawBandwidthControl() {
    ImGui::Text("Bandwidth:");
    ImGui::SetNextItemWidth(menuWidth - 20);
    
    // Bandwidth presets
    const double bandwidthPresets[] = {2400, 6000, 12000, 24000, 48000};
    const char* bandwidthLabels[] = {"2.4 kHz", "6 kHz", "12 kHz", "24 kHz", "48 kHz"};
    
    int currentPreset = -1;
    for (int i = 0; i < 5; i++) {
        if (std::abs(bandwidth - bandwidthPresets[i]) < 100) {
            currentPreset = i;
            break;
        }
    }
    
    if (ImGui::Combo("##bandwidth", &currentPreset, bandwidthLabels, 5)) {
        bandwidth = bandwidthPresets[currentPreset];
        
        // Update VFO bandwidth if available
        if (vfo) {
            static_cast<VFOManager::VFO*>(vfo)->setBandwidth(bandwidth);
        }
    }
}

void PluginGUI::drawStatusDisplay() {
    // Signal level meter
    ImGui::Text("Signal Level:");
    ImGui::ProgressBar(signalLevel / 100.0f, ImVec2(-1, 0), "");
    ImGui::SameLine();
    ImGui::Text("%.1f dB", 20.0f * std::log10(signalLevel + 1e-10f));
    
    // Noise level estimate
    ImGui::Text("Noise Level:");
    ImGui::ProgressBar(noiseLevel / 100.0f, ImVec2(-1, 0), "");
    ImGui::SameLine();
    ImGui::Text("%.1f dB", 20.0f * std::log10(noiseLevel + 1e-10f));
    
    // SNR estimate
    ImGui::Text("SNR Estimate:");
    ImGui::Text("%.1f dB", snrEstimate);
    
    // Filter status
    ImGui::Text("Filter Status:");
    ImGui::SameLine();
    if (noiseFilter && noiseFilter->isEnabled()) {
        ImGui::TextColored(ImVec4(0.0f, 1.0f, 0.0f, 1.0f), "Active");
    } else {
        ImGui::TextColored(ImVec4(1.0f, 0.5f, 0.0f, 1.0f), "Inactive");
    }
}

void PluginGUI::drawAdvancedSettings() {
    // Reset button
    if (ImGui::Button("Reset Filter", ImVec2(menuWidth - 20, 0))) {
        if (noiseFilter) {
            noiseFilter->reset();
            spdlog::info("PluginGUI: Filter reset requested");
        }
    }
    
    ImGui::Separator();
    
    // Performance information
    ImGui::Text("Performance:");
    ImGui::Text("CPU Usage: %.1f%%", 5.2f); // Placeholder - would need actual measurement
    ImGui::Text("Latency: %.1f ms", 2.1f);  // Placeholder - would need actual measurement
    
    ImGui::Separator();
    
    // Debug information
    if (ImGui::CollapsingHeader("Debug Info")) {
        ImGui::Text("Module: %s", moduleName.c_str());
        ImGui::Text("Filter Type: %s", filterTypeNames[filterType]);
        ImGui::Text("Sample Rate: %.0f Hz", 192000.0); // Would get from actual filter
        ImGui::Text("Buffer Size: %d samples", 1024);   // Would get from actual filter
    }
}

const char* PluginGUI::getFilterDescription(int type) {
    switch (type) {
        case 0: // Spectral Subtraction
            return "Estimates noise spectrum and subtracts it from the signal. "
                   "Good for stationary noise reduction.";
        case 1: // Adaptive Filter
            return "Learns noise characteristics and adapts in real-time. "
                   "Effective for varying noise conditions.";
        case 2: // Noise Blanker
            return "Detects and blanks impulsive noise spikes. "
                   "Ideal for removing static and impulse interference.";
        case 3: // Frequency Domain
            return "Applies filtering in frequency domain. "
                   "Provides sharp frequency selectivity and band limiting.";
        default:
            return "Unknown filter type.";
    }
}
