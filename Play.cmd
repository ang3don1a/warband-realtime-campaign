@echo off
setlocal
set "game=%~1"
if not defined game set "game=%~dp0mb_warband.exe"
if not exist "%game%" (
    echo Drag mb_warband.exe onto Play.cmd or pass the full path as the first argument.
    pause
    exit /b 1
)
"%~dp0build\WarbandSdkLoader.exe" --exe "%game%" --dll "%~dp0build\RealTimeCampaign.dll"
if errorlevel 1 (
    echo Launch failed. Check realtime_campaign.log in the game folder.
    pause
    exit /b 1
)
