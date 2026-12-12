# RealTimeCampaign

A single-player plugin for Mount & Blade: Warband 1.174. Stop your party on the campaign map and the world keeps moving. Press **Space** to pause, then press it again to resume.

Hold **Ctrl + Space** on the campaign map to run time at 10× speed. Either Ctrl key works. Release either key to return to normal speed. If you paused with Space, the shortcut leaves the game paused. It does not speed up menus or stack with the game's rest timer.

Time can also pass while you check inventory, troops, quests, character stats, notes or the game log, and in campaign menus and conversations. Other parties can reach you while you're sorting loot. Pause first if you need a moment.

The plugin leaves battles and 3D scenes alone. Space still jumps there. Loading a campaign resets manual pause.

## Play

Use a stock Windows installation of Warband 1.174, GOG or Steam. For Steam, start the client first. This is an alpha. Keep a separate save for testing.

1. Extract the release zip into its own folder. Keep `Play.cmd` next to the `build` folder.
2. Drag your game's `mb_warband.exe` onto `Play.cmd`. You can also run the command below from the extracted folder.
3. Pick Native, load a campaign and stop on the map. Try Space twice, then open inventory and repeat.

```powershell
.\Play.cmd 'C:\Games\Warband\mb_warband.exe'
```

The plugin writes `realtime_campaign.log` next to the game executable. Check for `[RT] ready` and `campaign loaded`. The game folder needs to be writable. The loader starts a new process. Launch Warband normally to play without the plugin.

## Test coverage

On GOG and Steam, a test build loaded a copy of a Native save and checked the campaign clock on the map, in inventory and after returning to the map. The test simulated Space, left Ctrl + Space and right Ctrl + Space. It measured normal speed, 10× speed on the map and zero progress while paused. It also checked that releasing Ctrl first did not toggle pause. Other menus, encounters during menus, battles and long campaigns need more playtesting.

## Build

Use [Warbfuncs](https://github.com/ang3don1a/warbfuncs) and LLVM-MinGW with the i686 target. The script expects the SDK checkout next to this repo. You can pass a different folder with `-SdkDir`.

```powershell
$env:WARBFUNCS_TOOLCHAIN = 'C:\tools\llvm-mingw\bin'
..\warbfuncs\build.ps1
.\build.ps1 -Test
```

This builds `build\RealTimeCampaign.dll`, copies `WarbfuncsLoader.exe` and runs the clock and input checks. The player zip includes both binaries. No development tools are needed to play.

## License

[MIT](LICENSE). Unofficial plugin. Game files are not included.
