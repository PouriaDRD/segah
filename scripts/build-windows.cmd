@echo off
setlocal
cd /d "%~dp0.." || exit /b 1
set "OUT=build\secure-rc1"
set "VSWHERE=%ProgramFiles(x86)%\Microsoft Visual Studio\Installer\vswhere.exe"
if not exist "%VSWHERE%" exit /b 1
set "VSROOT="
for /f "usebackq delims=" %%i in (`"%VSWHERE%" -latest -products * -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath`) do set "VSROOT=%%i"
if not defined VSROOT exit /b 1
call "%VSROOT%\Common7\Tools\VsDevCmd.bat" -arch=x64 -host_arch=x64
if errorlevel 1 exit /b 1
if not exist "%OUT%" mkdir "%OUT%"
if errorlevel 1 exit /b 1
if exist "%OUT%\segah.exe" del /q "%OUT%\segah.exe"
if exist "%OUT%\SHA256SUMS.txt" del /q "%OUT%\SHA256SUMS.txt"
set "FLAGS=/nologo /std:c++17 /utf-8 /EHsc /permissive- /Zc:__cplusplus /Zc:preprocessor /MT /O2 /W4 /guard:cf /GS /DNOMINMAX /DUNICODE /D_UNICODE /D_WIN32_WINNT=0x0A00 /DNTDDI_VERSION=0x0A000006"
set "INC=/Isrc /Isrc/ui /Isrc/graphics /Isrc/taskbar /Isrc/calendar"
cl %FLAGS% %INC% /Fo%OUT%\ /Fe%OUT%\security_url.exe tests\security_url.cpp
if errorlevel 1 exit /b 1
"%OUT%\security_url.exe"
if errorlevel 1 exit /b 1
cl %FLAGS% %INC% /Fo%OUT%\ /Fe%OUT%\security_parser.exe tests\security_parser.cpp src\calendar\jalali.cpp /link winhttp.lib
if errorlevel 1 exit /b 1
"%OUT%\security_parser.exe"
if errorlevel 1 exit /b 1
rc /nologo /fo "%OUT%\app.res" resources\app.rc
if errorlevel 1 exit /b 1
cl %FLAGS% %INC% /Fo%OUT%\ /Fe%OUT%\segah.exe ^
 src\main.cpp src\clock_app.cpp ^
 src\calendar\calendar_service.cpp src\calendar\jalali.cpp src\calendar\native_calendar.cpp ^
 src\graphics\card_motion.cpp src\graphics\composition_surface.cpp src\graphics\d2d_paint.cpp src\graphics\graphics_device.cpp ^
 src\taskbar\taskbar_clock_locator.cpp src\taskbar\tray_icon.cpp ^
 src\ui\about_window.cpp src\ui\tooltip_window.cpp "%OUT%\app.res" ^
 /link /SUBSYSTEM:WINDOWS /MANIFEST:NO /DYNAMICBASE /NXCOMPAT /HIGHENTROPYVA /guard:cf ^
 user32.lib gdi32.lib d2d1.lib dwrite.lib d3d11.lib dxgi.lib dcomp.lib dwmapi.lib shell32.lib shlwapi.lib ole32.lib oleaut32.lib uuid.lib uiautomationcore.lib winhttp.lib advapi32.lib comctl32.lib
if errorlevel 1 exit /b 1
dumpbin /headers /loadconfig "%OUT%\segah.exe" > "%OUT%\pe-report.txt"
if errorlevel 1 exit /b 1
powershell -NoProfile -File scripts\verify-build.ps1
if errorlevel 1 exit /b 1
echo Build and static PE checks passed. Not a malware certification.
exit /b 0
