# SDR++ Module Debug Monitor PowerShell Script
param(
    [switch]$Monitor,
    [switch]$Clean,
    [switch]$Rebuild
)

Write-Host "========================================" -ForegroundColor Cyan
Write-Host "SDR++ Module Debug Monitor" -ForegroundColor Cyan  
Write-Host "========================================" -ForegroundColor Cyan
Write-Host ""

# Set working directory to project root
Push-Location "$PSScriptRoot\..\.."

if ($Clean) {
    Write-Host "[CLEAN] Removing old logs and debug files..." -ForegroundColor Yellow
    Remove-Item "debug\logs\*" -ErrorAction SilentlyContinue -Recurse
    Remove-Item "..\SDRPlusPlus\sdrpp_windows_x64\hello_world_debug.log" -ErrorAction SilentlyContinue
    Write-Host "[CLEAN] Complete" -ForegroundColor Green
    Pop-Location
    return
}

if ($Rebuild) {
    Write-Host "[BUILD] Rebuilding debug module..." -ForegroundColor Yellow
    Push-Location "build"
    cmake --build . --config Release
    if ($LASTEXITCODE -eq 0) {
        Copy-Item "modules\Release\hello_world.dll" "..\..\SDRPlusPlus\sdrpp_windows_x64\modules\" -Force
        Write-Host "[BUILD] Module rebuilt and deployed successfully" -ForegroundColor Green
    } else {
        Write-Host "[BUILD] Build failed!" -ForegroundColor Red
        Pop-Location
        Pop-Location
        return
    }
    Pop-Location
}

# Check module status
$modulePath = "..\SDRPlusPlus\sdrpp_windows_x64\modules\hello_world.dll"
if (Test-Path $modulePath) {
    $moduleInfo = Get-Item $modulePath
    Write-Host "[OK] Module found: $($moduleInfo.Length) bytes, modified $($moduleInfo.LastWriteTime)" -ForegroundColor Green
} else {
    Write-Host "[ERROR] Module not found at $modulePath" -ForegroundColor Red
    Pop-Location
    return
}

if ($Monitor) {
    Write-Host "[MONITOR] Starting real-time log monitoring..." -ForegroundColor Yellow
    Write-Host "Press Ctrl+C to stop monitoring" -ForegroundColor Gray
    Write-Host ""
    
    # Start SDR++ in background
    $sdrppProcess = Start-Process -FilePath "..\SDRPlusPlus\sdrpp_windows_x64\sdrpp.exe" -PassThru -WindowStyle Normal
    
    # Monitor log files (multiple possible locations)
    $logFiles = @(
        "..\SDRPlusPlus\sdrpp_windows_x64\hello_world_debug.log",
        "debug\logs\hello_world_debug.log"
    )
    $initialContents = @{}
    
    try {
        while ($sdrppProcess -and !$sdrppProcess.HasExited) {
            foreach ($logFile in $logFiles) {
                if (Test-Path $logFile) {
                    $currentContent = Get-Content $logFile -Raw -ErrorAction SilentlyContinue
                    if ($currentContent -and $currentContent -ne $initialContents[$logFile]) {
                        $newLines = $currentContent.Replace($initialContents[$logFile], "").Trim()
                        if ($newLines) {
                            Write-Host "[$([System.IO.Path]::GetFileName($logFile))] $newLines" -ForegroundColor White
                        }
                        $initialContents[$logFile] = $currentContent
                    }
                }
            }
            Start-Sleep -Milliseconds 500
        }
    } catch {
        Write-Host "[MONITOR] Stopping..." -ForegroundColor Yellow
    }
} else {
    Write-Host "[INFO] Available options:" -ForegroundColor Cyan
    Write-Host "  -Monitor   : Start SDR++ and monitor logs in real-time" -ForegroundColor Gray
    Write-Host "  -Clean     : Remove old log files" -ForegroundColor Gray  
    Write-Host "  -Rebuild   : Rebuild and deploy the module" -ForegroundColor Gray
    Write-Host ""
    Write-Host "Example: .\debug_monitor.ps1 -Rebuild -Monitor" -ForegroundColor Yellow
}

Pop-Location
