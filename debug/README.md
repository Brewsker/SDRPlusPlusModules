# Debug Tools for SDR++ Module Development

This directory contains comprehensive debugging tools for SDR++ module development and troubleshooting.

## Directory Structure

```
debug/
├── scripts/           # Debug and monitoring scripts
│   ├── debug_module.bat      # Windows batch script for basic debugging
│   ├── debug_monitor.ps1     # PowerShell script with real-time monitoring
│   └── run_all_tests.ps1     # Comprehensive test suite
├── tools/             # Debug utilities and checkers
│   ├── check_exports.cpp     # DLL export verification tool
│   └── module_tester.cpp     # Interactive module testing tool
├── logs/              # Debug log output directory
└── README.md          # This file
```

## Quick Start

### 1. Build and Test Module
```powershell
# Rebuild module with debug features
.\scripts\debug_monitor.ps1 -Rebuild

# Check module exports
.\tools\check_exports.exe

# Start SDR++ with real-time monitoring
.\scripts\debug_monitor.ps1 -Monitor
```

### 2. Clean Debug Environment
```powershell
# Remove old logs
.\scripts\debug_monitor.ps1 -Clean
```

## Debug Features

### Module Debug Capabilities
- **Console Output**: Dedicated debug console window
- **File Logging**: Timestamped logs in `logs/` directory
- **Windows Debug Output**: Compatible with DebugView
- **Function Call Tracing**: Every SDK function call logged
- **Error Handling**: Comprehensive exception catching

### Monitoring Tools
- **Real-time Log Monitoring**: Live log file tailing
- **Export Verification**: DLL export checker
- **Module Load Testing**: Interactive testing without SDR++
- **Build Automation**: One-command rebuild and deploy

## Debug Output Locations

1. **Console Window**: Real-time output when module loads
2. **Log Files**: `debug/logs/hello_world_debug.log`
3. **SDR++ Directory**: `SDRPlusPlus/sdrpp_windows_x64/hello_world_debug.log`
4. **Windows Debug Output**: Use DebugView to capture OutputDebugString

## Troubleshooting

### Module Not Loading
1. Check exports: `.\tools\check_exports.exe`
2. Verify file placement: Check modules directory
3. Review logs: Check for loading errors
4. Test standalone: Use module tester tool

### No Debug Output
1. Ensure module is being loaded
2. Check log file permissions
3. Verify console allocation worked
4. Try Windows DebugView tool

### Build Issues
1. Run `.\scripts\debug_monitor.ps1 -Rebuild`
2. Check CMake configuration
3. Verify Visual Studio Build Tools

## Advanced Debugging

### Using Visual Studio Debugger
1. Build in Debug configuration
2. Attach to sdrpp.exe process
3. Set breakpoints in module code
4. Use mixed-mode debugging

### Performance Analysis
1. Use Visual Studio Performance Profiler
2. Monitor CPU usage in Task Manager
3. Check memory allocation patterns
4. Profile DSP algorithm performance

## Integration with SDR++

The debug system is designed to work seamlessly with SDR++ without interfering with normal operation:

- Debug console appears only when module loads
- Log files are created in non-intrusive locations
- Performance impact is minimal
- Can be disabled by rebuilding without debug flags
