Set-Content -Path "C:\Projects\ArucoDetection\run.bat" -Value @'
@echo off
cd /d C:\Projects\ArucoDetection\build
"C:\Program Files (x86)\Microsoft Visual Studio\18\BuildTools\Common7\IDE\CommonExtensions\Microsoft\CMake\CMake\bin\cmake.exe" --build . --config Release
if %errorlevel% neq 0 (
    echo Build failed!
    pause
    exit /b
)
echo.
echo === ArUco Tools ===
echo 1. Generate markers
echo 2. Detect markers
echo 3. Generate ChArUco board (print this)
echo 4. Calibrate camera
echo 5. Pose estimation (3D tracking)
echo.
set /p choice=Pick (1-5): 
if "%choice%"=="1" .\Release\generate.exe
if "%choice%"=="2" .\Release\detect.exe
if "%choice%"=="3" .\Release\generate_board.exe
if "%choice%"=="4" .\Release\calibrate.exe
if "%choice%"=="5" .\Release\pose.exe
pause
'@