# SDR++ Plugin Development Setup

## Quick Start (Windows)

This guide walks you through setting up the development environment and building the SDR++ Noise Filter Plugin.

### 1. Prerequisites Installation

The following dependencies have been set up for you:

- ✅ **CMake 4.1.1** - Build system generator  
- ✅ **Visual Studio Build Tools 2022** - C++ compiler and toolchain
- ✅ **vcpkg** - C++ dependency manager
- 🔄 **FFTW3** - Fast Fourier Transform library (installing...)
- 🔄 **GLFW3** - OpenGL windowing library (installing...)

### 2. Build Process

Once dependencies finish installing:

```powershell
# Navigate to project root
cd C:\Users\brook\OneDrive\Documents\Projects\sdrModules

# Configure build with vcpkg
mkdir build
cd build
cmake .. -DCMAKE_TOOLCHAIN_FILE=..\vcpkg\scripts\buildsystems\vcpkg.cmake

# Build the plugin
cmake --build . --config Release
```

### 3. Integration with SDR++

1. **Download SDR++** from https://github.com/AlexandreRouma/SDRPlusPlus/releases
2. **Extract** to a folder (e.g., `C:\SDRPlusPlus\`)
3. **Copy plugin** from `build\NoiseFilterPlugin\Release\noise_filter.dll` to SDR++ `modules\` folder
4. **Edit config**: Add to SDR++ `config.json`:
   ```json
   "modules": [
       "./modules/noise_filter.dll"
   ]
   ```
5. **Restart SDR++** and enable the module in Module Manager

### 4. Development Workflow

- **Code editing**: Use VS Code or Visual Studio
- **Building**: `cmake --build build --config Release`  
- **Testing**: `cd build && ctest`
- **Debugging**: Attach debugger to running SDR++ process

### 5. Plugin Features

- **4 Filter Types**: Spectral Subtraction, Adaptive Filter, Noise Blanker, Frequency Domain
- **Real-time Controls**: Threshold (-100 to 0 dB), Strength (0.0 to 1.0), Bandwidth
- **Status Display**: Signal level, noise level, SNR estimation
- **Advanced Settings**: Reset, performance metrics, debug info

### 6. Next Development Steps

1. **Test basic build** (in progress)
2. **Set up SDR++ development environment**
3. **Implement missing SDR++ headers/libraries**
4. **Test plugin loading in SDR++**
5. **Refine DSP algorithms**
6. **Add more filter types**
7. **Performance optimization**

### 7. Troubleshooting

**Build Issues:**
- Ensure all dependencies are installed via vcpkg
- Check CMake can find vcpkg toolchain file
- Verify Visual Studio Build Tools include C++ workload

**Plugin Loading Issues:**  
- Check DLL dependencies with `dumpbin /dependents noise_filter.dll`
- Verify SDR++ config.json syntax
- Check SDR++ logs for loading errors

**Performance Issues:**
- Profile with Visual Studio Performance Profiler
- Monitor CPU usage in Task Manager
- Adjust buffer sizes in plugin configuration

## Current Status

- ✅ Project structure created
- ✅ Git repository configured  
- ✅ Dependencies installing
- 🔄 Initial build test (next)
- ⏸️ SDR++ integration (pending build success)

The plugin is ready for development once dependencies finish installing!
