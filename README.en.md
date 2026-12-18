# Block AI Diplomacy Pop-ups

[中文](README.md)

A single-player mod for Civilization VI: Gathering Storm: the AI stops interrupting you with trade offers, demands, denouncements, warnings and praise, so your turns stay quiet; war declarations, first meetings, peace offers, delegations, embassies and friendship still pop up. A GameCore plugin for [Civ6DllLoader](https://github.com/sociometry/Civ6DllLoader); the loader is included.

Version 1.0.0. Steam Workshop: <https://steamcommunity.com/sharedfiles/filedetails/?id=3858000134>

## What it does

Diplomacy that an AI starts with you is, per category, either shown as in the base game (the full-screen leader scene) or blocked. A blocked message does not pop up and does not go to the notification panel; the AI's request is dropped before it starts a conversation, so the AI does not wait for an answer and its turn ends normally.

| Category | INI key | Default |
|---|---|---|
| Trade offers and demands (an alliance or open borders offered inside a trade counts here; trades that include peace count as peace) | `Trade` | block |
| Requests for an alliance, an alliance renewal or open borders (asked on their own) | `AllianceOpenBorders` | block |
| Denouncements, agenda complaints and warnings (don't settle near me, too many troops, stop spying, stop digging artifacts, stop converting my cities) | `DenounceWarnings` | block |
| Praise (agenda praise, hidden agendas included) | `Praise` | block |
| Peace (trades that include peace, peace offers) | `Peace` | pop-up |
| Delegations, embassies, declarations of friendship | `DelegationEmbassyFriend` | pop-up |
| War declarations | `WarDefeat` | pop-up |
| First meetings | `FirstMeet` | pop-up |

- A defeated leader's last words always pop up.
- **Your own diplomacy is not affected**: opening trades and talks with an AI yourself works normally, as in the base game. Diplomacy between AIs is not affected either.
- Single player only; in multiplayer and hotseat games the plugin does nothing.

## Install

1. Either:
   - subscribe on the Steam Workshop (link at the top of this page),
   - or download `AIDiploBlock-1.0.0.zip` from [Releases](https://github.com/bingyang1132/civ6-block-ai-diplomacy/releases) and extract the `AIDiploBlock` folder into the game's Mods folder (`Documents\My Games\Sid Meier's Civilization VI\Mods\`).
2. Enable "Block AI Diplomacy Pop-ups" in Additional Content.
3. Start a game (new or loaded). The first time, the Civ6DllLoader loader installs itself and asks you to restart the game; restart once, and the loader updates itself from then on. In the gear panel at the top right of the main menu, "enable GameCore plugins" must be ticked.
4. Loader already installed (gear button at the top right of the main menu)? Quit the game completely after enabling the mod and start it again.

## Settings

Open `Binaries\Win64\Plugins\GameCore\AIDiploBlock.ini` in the mod folder with Notepad, write `popup` or `block` for each category and save; it takes effect at the next new game or load. Every line in the file is explained. Without the file the defaults apply. There is no in-game settings screen.

A Workshop update of the mod overwrites this file; change it again after an update.

## Compatibility and notes

- A blocked request is simply dropped: neither accepted nor declined, and the AI does not ask again right away.
- A denouncement still takes effect, only without the scene. Ignoring a warning means you made no promise.
- If you set first meetings to block, the exchange of capital locations at the meeting does not happen; if you set war declarations to block, the war still starts, only without the scene.
- Requires Gathering Storm. Current game version only; after a game update the plugin notices the mismatch, stays inactive and writes a log line, and diplomacy pops up as in the base game.
- It replaces no interface files and changes no gameplay data, so it does not conflict with interface mods such as Harmony in Diversity (HD).
- **Not guaranteed to be compatible with DLL mods that do not use Civ6DllLoader (mods that replace the whole GameCore); DLL mods that use Civ6DllLoader are compatible in principle. If you run into a bug, first check whether a DLL mod that does not use Civ6DllLoader is enabled.**
- If another Civ6DllLoader plugin has already changed the same diplomacy step, this mod switches itself off: diplomacy pops up as in the base game and the log says so.
- Saves: the mod writes nothing into saves; you can turn it on or off at any time.

Log: `Logs\Civ6DllLoader_Loader.log` in the game's user folder (the Civilization VI folder under Documents). When it works it has a line `[AIDiploBlock] 1.0.0 loaded` and one `blocked …` line per blocked message; when it stays inactive there is a `NOT hooking` line with the reason.

## How it differs from "单人游戏屏蔽大部分交互"

Millcream's Workshop mod [单人游戏屏蔽大部分交互](https://steamcommunity.com/sharedfiles/filedetails/?id=3819111378) ("block most interactions in single player") also reduces interruptions in single player; the two mods work differently and cover different things. **Please do not enable both.**

- 单人游戏屏蔽大部分交互: Lua only, no loader needed; it replaces the diplomacy screen and requires Quick Deals; it declines AI requests automatically, blocks the trade screen, and also hides the pop-ups for completed technologies and civics, eurekas and inspirations, and historic moments.
- This mod: needs Civ6DllLoader (included); it only handles diplomacy that an AI starts, and opening trades and talks with an AI yourself works normally; each category can be set to pop up or be blocked; other pop-ups such as technologies, civics and historic moments are outside its scope.

## Thanks

Civ6DllLoader's shell and runtime are included with the loader author's permission (unchanged, see [THIRD_PARTY_Civ6DllLoader.txt](THIRD_PARTY_Civ6DllLoader.txt)): <https://github.com/sociometry/Civ6DllLoader>.

Thanks to Claude for its help.

## Building from source

Needs: Visual Studio 2022 or Build Tools (C++ x64) and the [Civ6DllLoader 1.5.5](https://github.com/sociometry/Civ6DllLoader/releases) release (extracted; `SDK\HookAPI.h` is not distributed with this repository, sha256 `e1c74f2e8800b07c107e499a3d6ce1c6ed8f7fd94d319995619b354b016ae8f5`).

```
build.cmd <extracted release>\SDK
```

`build.cmd` checks the sha256 of the loader files, checks that the mod id matches the loader SQL, builds the plugin and assembles `out\Mods\AIDiploBlock\` (copy it into the game's Mods folder). This repository contains no tests.

## Layout

| Path | Content |
|---|---|
| `src/` | plugin source and version resource |
| `mod/` | mod folder template: modinfo, settings file `AIDiploBlock.ini`, `Config/AIDiploBlock_LoaderShell.sql` for the loader |
| `build.cmd` | builds and assembles the mod folder |

## License

Not affiliated with or endorsed by Firaxis Games or 2K. No game files are included in this repository or the release packages.

MIT ([LICENSE](LICENSE)). The two bundled Civ6DllLoader files are not covered; see [THIRD_PARTY_Civ6DllLoader.txt](THIRD_PARTY_Civ6DllLoader.txt).
