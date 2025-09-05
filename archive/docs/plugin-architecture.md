# SDR++ Plugin Architecture Documentation

## Overview

This document describes the architecture and design patterns used in the SDR++ Noise Filter Plugin. The plugin follows SDR++ conventions and implements real-time signal processing for noise reduction.

## Plugin Architecture

### Core Components

1. **Module Entry Point** (`main.cpp`)
   - Implements SDR++ module interface
   - Handles plugin lifecycle (init, create, delete)
   - Manages configuration and VFO integration

2. **DSP Engine** (`NoiseFilter.cpp/.h`)
   - Real-time signal processing algorithms
   - Multiple filter implementations
   - Optimized for low-latency processing

3. **User Interface** (`PluginGUI.cpp/.h`)
   - Dear ImGui-based controls
   - Real-time parameter adjustment
   - Status display and monitoring

### Signal Flow

```
SDR++ VFO → NoiseFilter Input → Processing → NoiseFilter Output → Audio/Recording
                ↓
        [Parameter Control via GUI]
```

## Filter Algorithms

### 1. Spectral Subtraction
- **Purpose**: Remove stationary background noise
- **Method**: Estimate noise spectrum and subtract from signal
- **Best for**: Constant noise sources (fans, hum, white noise)

### 2. Adaptive Filter
- **Purpose**: Learn and adapt to changing noise patterns
- **Method**: LMS adaptive algorithm with coefficient updates
- **Best for**: Variable noise conditions and interference

### 3. Noise Blanker
- **Purpose**: Remove impulsive noise
- **Method**: Threshold detection and signal blanking
- **Best for**: Static, clicks, and impulse interference

### 4. Frequency Domain Filter
- **Purpose**: Precise frequency selectivity
- **Method**: FIR filtering with configurable characteristics
- **Best for**: Band limiting and frequency-specific noise

## Performance Considerations

### Real-Time Requirements
- Maximum processing latency: 5ms
- Sample rates: 8 kHz to 10 MHz
- Buffer sizes: 512-4096 samples

### Memory Management
- Pre-allocated processing buffers
- Lock-free data structures for audio thread
- SIMD optimizations where applicable

### Threading Model
- GUI thread: Parameter updates and display
- Audio thread: Real-time signal processing
- Configuration thread: Settings persistence

## Configuration Management

### Parameters
- **Filter Type**: Algorithm selection (0-3)
- **Threshold**: Noise floor in dB (-100 to 0)
- **Strength**: Filter aggressiveness (0.0 to 1.0)
- **Bandwidth**: Processing bandwidth in Hz

### Persistence
- JSON-based configuration storage
- Auto-save on parameter changes
- Per-instance settings support

## Integration with SDR++

### VFO Integration
- Connects to SDR++ VFO manager
- Receives I/Q samples from selected VFO
- Outputs processed samples to audio chain

### Module Interface
- Implements standard SDR++ module callbacks
- Supports enable/disable functionality
- Integrates with module manager

### GUI Integration
- Uses SDR++ Dear ImGui framework
- Follows SDR++ theming and styling
- Integrates with main application menu

## Build System

### CMake Configuration
- Cross-platform build support
- Dependency management (FFTW3, SDR++ core)
- Platform-specific optimizations

### Dependencies
- **Required**: FFTW3, SDR++ core libraries
- **Optional**: Catch2 (testing), Doxygen (docs)

## Testing Strategy

### Unit Tests
- Algorithm correctness verification
- Parameter boundary testing
- Performance benchmarking

### Integration Tests
- SDR++ module interface compliance
- GUI functionality testing
- Configuration persistence testing

## Future Enhancements

### Planned Features
- Automatic noise detection
- Machine learning-based classification
- Additional filter algorithms (Wiener, Kalman)
- Real-time spectrum analysis

### Performance Improvements
- GPU acceleration for complex algorithms
- Advanced SIMD optimizations
- Multi-threaded processing for high sample rates

## Development Guidelines

### Code Standards
- C++17 standard compliance
- Doxygen documentation for all public APIs
- RAII memory management
- Exception safety guarantees

### Performance Guidelines
- Minimize allocations in audio thread
- Use lock-free data structures
- Profile regularly for bottlenecks
- Optimize for cache efficiency

### Testing Requirements
- Unit test coverage > 80%
- Integration tests for all major features
- Performance regression testing
- Cross-platform compatibility verification
