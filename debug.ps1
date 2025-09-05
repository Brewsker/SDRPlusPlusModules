# Master Debug Launcher for SDR++ Module Development
# Usage: .\debug.ps1 [options]

param(
    [switch]$All,      # Run full debug suite
    [switch]$Quick,    # Quick rebuild and test
    [switch]$Monitor,  # Start monitoring only
    [switch]$Clean,    # Clean all debug files
    [switch]$Help      # Show help
)

function Show-Help {
    Write-Host "SDR++ Module Debug Launcher" -ForegroundColor Cyan
    Write-Host "============================" -ForegroundColor Cyan
    Write-Host ""
    Write-Host "Usage: .\debug.ps1 [options]" -ForegroundColor White
    Write-Host ""
    Write-Host "Options:" -ForegroundColor Yellow
    Write-Host "  -All       Run complete debug suite (rebuild, test, monitor)" -ForegroundColor Gray
    Write-Host "  -Quick     Quick rebuild and basic test" -ForegroundColor Gray
    Write-Host "  -Monitor   Start SDR++ with real-time log monitoring" -ForegroundColor Gray
    Write-Host "  -Clean     Clean all debug files and logs" -ForegroundColor Gray
    Write-Host "  -Help      Show this help message" -ForegroundColor Gray
    Write-Host ""
    Write-Host "Examples:" -ForegroundColor Yellow
    Write-Host "  .\debug.ps1 -All      # Complete development cycle" -ForegroundColor Gray
    Write-Host "  .\debug.ps1 -Quick    # Quick test after changes" -ForegroundColor Gray
    Write-Host "  .\debug.ps1 -Monitor  # Just monitor existing module" -ForegroundColor Gray
}

if ($Help) {
    Show-Help
    return
}

Write-Host "========================================" -ForegroundColor Cyan
Write-Host "SDR++ Module Debug Suite" -ForegroundColor Cyan
Write-Host "========================================" -ForegroundColor Cyan
Write-Host ""

if ($Clean -or $All) {
    Write-Host "[1/4] Cleaning debug environment..." -ForegroundColor Yellow
    & "debug\scripts\debug_monitor.ps1" -Clean
}

if ($Quick -or $All) {
    Write-Host "[2/4] Rebuilding module..." -ForegroundColor Yellow
    & "debug\scripts\debug_monitor.ps1" -Rebuild
    
    if ($LASTEXITCODE -ne 0) {
        Write-Host "[ERROR] Build failed! Stopping." -ForegroundColor Red
        return
    }
}

if ($All) {
    Write-Host "[3/4] Testing module exports..." -ForegroundColor Yellow
    if (Test-Path "build\debug\tools\Release\check_exports.exe") {
        & "build\debug\tools\Release\check_exports.exe"
    } else {
        Write-Host "[WARNING] Export checker not found, skipping test" -ForegroundColor Yellow
    }
}

if ($Monitor -or $All -or $Quick) {
    Write-Host "[4/4] Starting SDR++ with monitoring..." -ForegroundColor Yellow
    Write-Host "Press Ctrl+C to stop monitoring" -ForegroundColor Gray
    Write-Host ""
    & "debug\scripts\debug_monitor.ps1" -Monitor
}

if (-not ($All -or $Quick -or $Monitor -or $Clean)) {
    Show-Help
}
