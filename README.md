# RealTimeCampaign

Stop your party on the campaign map and the world keeps moving. RealTimeCampaign is a single-player plugin for Mount & Blade: Warband 1.174 on Windows.

**[Download the Windows ZIP](https://github.com/ang3don1a/warband-realtime-campaign/releases/download/v0.1.0-alpha/warband-realtime-campaign-0.1.0-alpha-win32.zip)** · [Release notes and SHA-256](https://github.com/ang3don1a/warband-realtime-campaign/releases/tag/v0.1.0-alpha)

## Controls

Press **Space** to pause, then press it again to resume.

Hold **Ctrl + Space** on the campaign map to run time at 10× speed. Either Ctrl key works. Release either key to return to normal speed. If you paused with Space, the shortcut leaves the game paused. It does not speed up menus or stack with the game's rest timer.

Time can also pass while you check inventory, troops, quests, character stats, notes or the game log, and in campaign menus and conversations. Other parties can reach you while you're sorting loot. Pause first if you need a moment.

The plugin leaves battles and 3D scenes alone. Space still jumps there. Loading a campaign resets manual pause.

## Play

Use a stock Windows installation of Warband 1.174, GOG or Steam. For Steam, start the client first. This is an alpha. Keep a separate save for testing.

1. Extract the Windows ZIP into its own folder. Keep `Play.cmd` next to the `build` folder. The GitHub source archives omit the loader and plugin.
2. Drag your game's `mb_warband.exe` onto `Play.cmd`. You can also run the command below from the extracted folder.
3. Pick Native, load a campaign and stop on the map. Try Space twice, then open inventory and repeat.

```powershell
.\Play.cmd 'C:\Games\Warband\mb_warband.exe'
```

The loader starts a new game process. Launch Warband normally to play without the plugin. To uninstall, close the game and delete the extracted folder.

## Checking the clock

The plugin records window changes and manual pauses in `realtime_campaign.log` beside the game executable, or in `%LOCALAPPDATA%\Warbfuncs` if that folder is read-only. Look for `[RT] ready` and `campaign loaded`.

Compare `hours` when you enter inventory (`window=7`) and return to the map (`window=6`). This is the total number of campaign hours. In Native, one real minute at normal speed is about 15 game hours. `active` means the window allows the clock to run. `paused` is the manual pause flag. Copy the log before relaunching if you want to report a problem.

## Test coverage

On GOG and Steam, a test build loaded a copy of a Native save and checked the campaign clock on the map, in inventory and after returning to the map. The test simulated Space, left Ctrl + Space and right Ctrl + Space. It measured normal speed, 10× speed on the map and zero progress while paused. It also checked that releasing Ctrl first did not toggle pause. On Steam, a 105-second inventory test advanced the campaign by 26.15 hours and crossed midnight. The new date was visible back on the map. Other menus, encounters during menus, battles and long campaigns need more playtesting.

## Build

The player ZIP includes everything you need to play. To build the plugin from source, download the Windows SDK ZIP from [Warbfuncs v0.1.0-alpha](https://github.com/ang3don1a/warbfuncs/releases/tag/v0.1.0-alpha).

Extract the `warbfuncs` folder next to this repository. The SDK ZIP includes the compiled library and loader. Use LLVM-MinGW 20261202 (MSVCRT) with the i686 target. Pass `-SdkDir` to use a different SDK location.

```powershell
$env:WARBFUNCS_TOOLCHAIN = 'C:\tools\llvm-mingw\bin'
.\build.ps1 -Test
```

This builds `build\RealTimeCampaign.dll`, copies `WarbfuncsLoader.exe` and runs the clock and input checks. If you cloned [Warbfuncs](https://github.com/ang3don1a/warbfuncs) from source, run `..\warbfuncs\build.ps1` first.

## License

[MIT](LICENSE). Unofficial plugin. Game files are not included.
