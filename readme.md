# Hela - Blueberry Set

**Version 1.0.0 · eqagunn · 14 December 2026 · Windows x64**

Manage the Blueberry wreath, necklace, backpack and fur pattern. The default configuration unlocks the set and leaves the Get Rewards button visible.

## Installation

1. Close Hela and back up your entire save folder, including the local player profile and world saves.
2. Install one [Ultimate ASI Loader](https://github.com/ThirteenAG/Ultimate-ASI-Loader) Win64 DLL beside `Hela-Win64-Shipping.exe` in `Hela\Binaries\Win64`. If a working loader is already installed, keep it.
3. Copy `HelaBlueberrySet.asi` into `Hela\Binaries\Win64\plugins`. You can place `HelaBlueberrySet.ini` beside it. The plugin creates a missing INI on launch if the folder is writable and leaves an existing INI untouched.
4. Start Hela and load a world in solo play. Outfit changes take effect when the game synchronizes the player profile.

### Loader DLLs

The reference executable imports five DLLs that Ultimate ASI Loader supports on Win64. Choose **one** of `version.dll`, `dsound.dll`, `dxgi.dll`, `winmm.dll` or `winhttp.dll`. This list is based on the executable's import table and the loader's [Win64 support list](https://github.com/ThirteenAG/Ultimate-ASI-Loader#description). Each variant still needs in-game validation.

## Configuration

Edit the INI while the game is closed. Use true/false or 1/0. Missing keys use these defaults.

| Setting | Default | Effect |
| --- | --- | --- |
| HaveBlueberrySet | true | Adds missing pieces. **False actively unequips and removes all four pieces**, including pieces earned separately. |
| HideGetRewardsButton | false | Set to true to hide Get Rewards on the main menu. The startup subscription prompt remains under game control. |
| LogFile | false | Set to true to write a fresh timestamped log beside the ASI each launch. |

### Unlocking

The plugin adds missing items to the local profile during gameplay synchronization. It leaves the current outfit unchanged. If the plugin adds any pieces, it requests the game's Blueberry notification once the introductory cave requirement is met. If you quit before then, the unlock can persist but the pending notification is lost. A complete set does not trigger a new request on the next launch.

The plugin does not change subscription settings or write the original reward flags directly.

### Removing the set

Set `HaveBlueberrySet=false`, restart, load a world and save normally. The plugin removes matching entries from the local outfit and ownership list. It leaves other items and the guest outfit alone. Hela chooses the appearance of empty slots. The plugin also removes the mannequin display layer for the loaded world. Load and save each affected world to persist that change.

The plugin prevents the identified gameplay grant from restoring the set during removal. Hela can grant it again after uninstalling if the original reward is active. Switching back to true unlocks the pieces again without restoring the previous outfit.

## Uninstallation

Close Hela and remove the ASI, INI and optional log file. Profile and world changes already saved remain in place. Restore the backup for an exact rollback. To leave ownership alone, uninstall the ASI. Setting HaveBlueberrySet to false performs removal.

## Compatibility

Tested with Steam build 27034156 on Windows x64 in solo play. Multiplayer, split-screen and other builds are unverified. Close the game before removing the ASI. The executable on disk is unchanged.

The plugin locates code by scanning for unique byte patterns. Missing or ambiguous required matches disable the affected group. Game updates can still change data layouts or behavior.

## Troubleshooting

Enable `LogFile` and inspect `HelaBlueberrySet.log` after launching. Check for `Gameplay hooks installed`. If the log is missing, verify the loader, plugin folder, filename and write permissions. A menu conflict can disable button hiding independently. If the log reports an incomplete rollback, close the game before loading a save and remove the ASI.

## License

MIT. See LICENSE. No game files or ASI loader are included.
