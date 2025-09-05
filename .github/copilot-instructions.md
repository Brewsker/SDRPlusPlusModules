# 🔗 Reference

Always refer to the official SDR++ plugin/module interface documentation for up-to-date requirements and integration details:
- [SDR++ GitHub](https://github.com/AlexandreRouma/SDRPlusPlus)
- [SDR++ Wiki/Docs](https://github.com/AlexandreRouma/SDRPlusPlus/wiki) (if available)

## ⚙️ Build & Integration Steps

### Development Environment Setup
- Install required dependencies: CMake, FFTW3, GLFW, libvolk (for SIMD), zstd
- Use GCC 8+ or MSVC 2019+ for C++17 support
- Set up SDR++ development build following official build instructions

### Building the Plugin
- Use CMake to configure and build your plugin as a DLL (Windows) or SO (Linux)
- Link against sdrpp_core library and required DSP dependencies
- Example CMakeLists.txt should specify required dependencies and output type
- Use `sdrpp_module.cmake` from SDR++ repo for standardized module builds

### Integrating with SDR++
- Place the built DLL/SO in the SDR++ `modules` directory
- Update the SDR++ config (`root_dev/config.json`) to include your plugin in the `modules` list
- Restart SDR++ to load the new module
- Use SDR++ Module Manager UI to enable/disable modules at runtime

## 🧩 SDR++ Module Interface & Architecture

### Module Types & Categories
- **Sources**: Input modules (RTL-SDR, file input, network sources)
- **Sinks**: Output modules (audio output, file recording, network streaming)
- **Decoders**: Signal processing modules (AM/FM demod, digital decoders)
- **Misc**: Utility modules (frequency manager, recorder, signal processors)

### Core Plugin Interface
- Implement `_CREATE_` and `_DELETE_` export functions
- Use `ModuleManager` class for module lifecycle management
- Implement `init()`, `postInit()`, `enable()`, `disable()` methods
- Handle GUI rendering in `draw()` method using Dear ImGui

### Signal Processing Pipeline
- Use `dsp::stream` for real-time signal flow
- Implement proper buffering and flow control
- Connect to VFO (Variable Frequency Oscillator) outputs
- Process complex float samples (I/Q data) in real-time

## 🛡️ Error Handling & Logging

- Implement robust error handling in all DSP and plugin interface code
- Use logging to record errors, warnings, and important events for debugging and analysis
- Prefer exceptions or error codes as appropriate for C++
- Use SDR++ logging system: `spdlog::error()`, `spdlog::warn()`, `spdlog::info()`

## 🧠 Memory Management & Performance

### Real-Time Processing Guidelines
- Use ring buffers and lock-free data structures for audio/RF processing
- Minimize memory allocations in the signal processing thread
- Pre-allocate buffers during initialization
- Use SIMD optimizations (libvolk) for DSP operations
- Profile memory usage and CPU performance regularly

### Cross-Platform Considerations
- Handle Windows DLL exports vs Linux SO visibility
- Use CMake for cross-platform dependency management
- Test on both x64 and ARM architectures where applicable
- Consider endianness for binary data processing

## 🚦 Threading & Real-Time Processing

- Ensure thread safety in DSP and plugin code, especially when processing real-time signals
- Minimize latency and avoid blocking operations in the signal path
- Use lock-free data structures or proper synchronization where needed
- Separate GUI thread from signal processing thread
- Use atomic operations for shared state between threads

## 🐛 Debugging & Development Workflow

### Plugin Development & Testing
- Use SDR++ development build with debug symbols
- Load plugins dynamically during development without restarting SDR++
- Use breakpoints and step debugging in IDE (VS Code/Visual Studio)
- Monitor plugin resource usage and memory leaks
- Test with various SDR hardware and signal conditions

### Configuration & UI Integration
- Implement plugin settings using SDR++ config system
- Create Dear ImGui interfaces for user controls
- Save/restore plugin state in config files
- Handle plugin enable/disable gracefully
- Provide user feedback for plugin status and errors

## 🤝 Collaboration & Contribution

- Use version control (e.g., git) for all code changes
- Perform code reviews for all major changes and new features
- Document design decisions and trade-offs in code comments or markdown files
- Follow SDR++ coding standards and contribution guidelines
- Reference existing SDR++ modules as implementation examples

## 📖 Reference Implementation Examples

### Study Existing Modules
- `radio` module: Basic demodulation and audio processing
- `recorder` module: File I/O and data streaming
- `noise_reduction` modules: Existing noise filtering techniques
- `frequency_manager`: Configuration and state management patterns
- Review module CMakeLists.txt files for build configuration examples

## SDR++/C++ Plugin Best Practices
...existing code...
# Copilot Instructions for SDR++ Signal Processing Plugin Development (C++/CMake)

## 🧠 Smart Dev Task Guidelines

### 1️⃣ Code Quality Standards
- Provide bug-free, well-commented C++ code
- Use modern C++ (C++17 or later) for type safety and maintainability
- Implement clean, modular architecture (separation of DSP, plugin interface, and utility code)
- Start with core plugin interface, DSP logic, and supporting classes with Doxygen comments

### 2️⃣ Development Workflow
- Make incremental edits to workspace files using available tools
- Use semantic_search and grep_search to explore codebase before making changes
- Create new files as needed using create_file
- Read files first with read_file to understand current state
- Use CMake for build configuration and DLL/SO output

### 3️⃣ Project Standards
- No placeholders; start with the main plugin entry file (e.g., `NoiseFilterPlugin.cpp`, `CMakeLists.txt`)
- Check code compatibility, file naming conventions (PascalCase for classes, camelCase for functions/variables)
- Include all required C++/CMake dependencies in `CMakeLists.txt`
- Test changes incrementally using SDR++ and unit tests

### 4️⃣ SDR++/C++ Plugin Guidelines
- Use C++ for all plugin code
- Follow SDR++ plugin/module interface requirements
- Comment on function definitions and complex logic using Doxygen
- Follow C++ coding standards and conventions

### 5️⃣ Testing & Quality
- Use Catch2 or GoogleTest for unit and integration tests (C++)
- Use C++ classes/structs for data models
- Apply changes directly to workspace files and create new files as needed
- Validate edits with get_errors tool after making changes

## 🔍 Code Review Standards

### 1️⃣ Review Process
- Summarize unclear areas in instructions, ask clarification questions
- Identify potential edge cases (DSP, threading, memory)
- Review feature specifications and plugin integration flows

### 2️⃣ Quality Checks
- Check for potential flaws, missing elements, simplifications
- Validate security concerns, performance implications (real-time DSP)
- Make educated assumptions when specifications are unclear

## 📚 Specification Creation

### 1️⃣ Documentation Standards
- Create detailed program specifications
- Include features, components, DSP classes, plugin interface, types
- Use Doxygen comments for all public functions and complex logic
- Consider error handling, logging, and user experience (plugin integration)

### 2️⃣ Implementation Standards
- Implement specifications by editing existing workspace files
- Create new files as needed using file editing tools
- Ensure full functionality
- Document decisions and trade-offs


## SDR++/C++ Plugin Best Practices

### Code Style
- Use PascalCase for classes, camelCase for variables/functions
- Use RAII and smart pointers for resource management
- Prefer modular, reusable DSP components

### Architecture
- Separate DSP logic, plugin interface, and utility code
- Structure projects with logical folder organization (e.g., `NoiseFilterPlugin/`, `src/`, `tests/`)

### Testing
- Write unit tests for all DSP and plugin interface code
- Use descriptive test names that explain the scenario
- Implement integration tests for plugin workflows
- Maintain high test coverage for core functionality

### Performance
- Optimize DSP algorithms for real-time performance
- Use SIMD and efficient data structures where appropriate
- Minimize memory and resource usage

This workspace follows modern C++ and SDR++ plugin best practices for signal processing module development.

## 🖥️ Development Environment Notes

### SDR++ Install Location
- The runtime and source code for SDR++ can be found UP one directory from the project root folder
- The typical path is C:\Users\brook\OneDrive\Documents\Projects\

### Codebase/Project Organization
- Keep a clean root to the best of your ability.
- Use subfolders for modules, DSP components, utilities, and tests
- Follow consistent naming conventions for files and folders

### Windows PowerShell Considerations
- Use `;` instead of `&&` for command chaining in PowerShell (e.g., `cd build; cmake ..` instead of `cd build && cmake ..`)
- PowerShell syntax differs from bash - avoid bash-specific operators
- Use PowerShell-compatible path separators and command syntax

### Process Management
- Before starting SDR++ or development servers, check for existing instances to avoid port conflicts
- Use `Get-Process` to check for running SDR++ instances: `Get-Process sdrpp -ErrorAction SilentlyContinue`
- Stop existing processes before launching new development builds to prevent conflicts
