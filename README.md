# 屏蔽AI外交弹窗

[English](README.en.md)

《文明 VI：风云变幻》单机模组：AI 不再用交易提案、索要、谴责、警告、夸奖打断你，回合清静；宣战、初次见面、求和、代表团、使馆、友谊照旧弹出。基于 [Civ6DllLoader](https://github.com/sociometry/Civ6DllLoader) 的 GameCore 插件，加载器已随附。

版本 1.0.0。创意工坊：<https://steamcommunity.com/sharedfiles/filedetails/?id=3858000134>

## 效果

AI 主动找你的外交，按类别二选一：照原版弹出整屏领袖画面，或者屏蔽。被屏蔽的不弹出、不进通知栏；AI 的请求在它开口之前就作废了，所以 AI 不等你回答，它的回合照常结束。

| 类别 | INI 键 | 默认 |
|---|---|---|
| 交易提案和索要（交易里附带的同盟、开放边境也算这一类；带和平协议的算求和） | `Trade` | 屏蔽 |
| 同盟、续约同盟、开放边境（单独发来的请求） | `AllianceOpenBorders` | 屏蔽 |
| 谴责、议程批评和各种警告（别在我附近建城、部队太多、停止间谍活动、停止挖文物、停止传教） | `DenounceWarnings` | 屏蔽 |
| 夸奖（议程夸奖，含隐藏议程） | `Praise` | 屏蔽 |
| 求和（带和平协议的交易、讲和） | `Peace` | 弹出 |
| 代表团、使馆、宣布友谊 | `DelegationEmbassyFriend` | 弹出 |
| 宣战 | `WarDefeat` | 弹出 |
| 初次见面 | `FirstMeet` | 弹出 |

- 文明灭亡时的遗言总是弹出。
- **你自己的外交不受影响**：你主动找 AI 交易、谈判照常可用，和原版一样。AI 之间的外交也不受影响。
- 只在单机游戏里起作用；联机、热座时什么都不做。

## 安装

1. 二选一：
   - 在创意工坊订阅（链接见本页开头）；
   - 或从 [Releases](https://github.com/bingyang1132/civ6-block-ai-diplomacy/releases) 下载 `AIDiploBlock-1.0.0.zip`，把里面的 `AIDiploBlock` 文件夹解压到游戏的 Mods 文件夹（`文档\My Games\Sid Meier's Civilization VI\Mods\`）。
2. 在游戏的“额外内容”里启用 “屏蔽AI外交弹窗”。
3. 开一局（新游戏或读档都行）。第一次会自动装好加载器 Civ6DllLoader 并提示重启游戏，重启一次即可，以后加载器会自动更新。主菜单右上角齿轮面板里的“启用游戏核心插件”要勾上。
4. 已经装过加载器的（主菜单右上角有齿轮按钮）：启用后完全退出游戏，再重新启动。

## 设置

用记事本打开模组文件夹里的 `Binaries\Win64\Plugins\GameCore\AIDiploBlock.ini`，每一类写 `popup`（弹出）或 `block`（屏蔽），保存后下一次开新局或读档生效。文件里每一行都有说明。删掉这个文件等于使用默认值。没有游戏内设置界面。

创意工坊更新本模组时会覆盖这个文件，更新后要重新改一次。

## 兼容性和注意事项

- 被屏蔽的请求直接作废，不算答应也不算拒绝；AI 不会马上再提一遍。
- 谴责照样生效，只是不弹画面。警告放着不管，就是你什么都没答应。
- 把初次见面改成屏蔽时，见面时交换首都位置等信息的那一步不会发生；把宣战改成屏蔽时，宣战照样生效，只是不弹画面。
- 需要“风云变幻”。只支持当前游戏版本；游戏更新后，插件发现版本不对会自动不生效、写一行日志，外交照原版弹出。
- 不替换任何界面文件，也不改游戏规则数据，所以和“和而不同”（HD）这类界面模组不冲突。
- **与不基于 Civ6DllLoader 的 DLL 模组（整体替换游戏核心的模组）不保证兼容；基于 Civ6DllLoader 的 DLL 模组原则上都兼容。遇到 bug 时，请优先检查是否启用了不基于 Civ6DllLoader 的 DLL 模组。**
- 如果另一个 Civ6DllLoader 插件已经先改动了同一处外交处理，本模组会自动不生效，外交照原版弹出，并在日志里写一行。
- 存档：本模组不往存档里写任何东西，随时可以开关。

日志：游戏用户文件夹（文档下的文明6文件夹）里的 `Logs\Civ6DllLoader_Loader.log`。正常时有一行 `[AIDiploBlock] 1.0.0 loaded`，每屏蔽一条记一行 `blocked …`；不生效时有一行 `NOT hooking`，后面写着原因。

## 和“单人游戏屏蔽大部分交互”的区别

创意工坊上 Millcream 的 [单人游戏屏蔽大部分交互](https://steamcommunity.com/sharedfiles/filedetails/?id=3819111378) 也是为了减少单机里的打扰，两个模组的做法和范围不同。**请不要和它同时启用。**

- 单人游戏屏蔽大部分交互：只用 Lua，不需要加载器；替换外交界面，需要开启“快速交易”；会自动拒绝 AI 的请求、屏蔽交易界面，还会隐藏科技和市政完成、尤里卡和鼓舞、历史时刻的弹窗。
- 本模组：需要 Civ6DllLoader（已随附）；只管 AI 主动发起的外交，你主动找 AI 交易、谈判照常可用；每一类可以单独选择弹出或屏蔽；科技、市政、历史时刻等其他弹窗不在本模组的范围内。

## 致谢

Civ6DllLoader 的薄壳和加载器本体经加载器作者同意随附（原样未改，见 [THIRD_PARTY_Civ6DllLoader.txt](THIRD_PARTY_Civ6DllLoader.txt)）：<https://github.com/sociometry/Civ6DllLoader>。

感谢 Claude 的帮助。

## 从源码构建

需要：Visual Studio 2022 或 Build Tools（C++ x64）、[Civ6DllLoader 1.5.5](https://github.com/sociometry/Civ6DllLoader/releases) 的发布包（解压即可；`SDK\HookAPI.h` 不随本仓库分发，sha256 `e1c74f2e8800b07c107e499a3d6ce1c6ed8f7fd94d319995619b354b016ae8f5`）。

```
build.cmd <解压目录>\SDK
```

`build.cmd` 核对加载器文件的 sha256，检查模组 id 与加载器接入的 SQL 一致，编译插件，组装 `out\Mods\AIDiploBlock\`（复制到游戏的 Mods 文件夹即可）。本仓库不含测试。

## 目录

| 路径 | 内容 |
|---|---|
| `src/` | 插件源码和版本资源 |
| `mod/` | 模组文件夹模板：modinfo、设置文件 `AIDiploBlock.ini`、加载器接入用的 `Config/AIDiploBlock_LoaderShell.sql` |
| `build.cmd` | 构建并组装模组文件夹 |

## 许可

本模组与 Firaxis Games、2K 没有关联，也未经其认可；仓库和发布包里不含任何游戏文件。

MIT（[LICENSE](LICENSE)）。不包括随附的两个 Civ6DllLoader 文件，见 [THIRD_PARTY_Civ6DllLoader.txt](THIRD_PARTY_Civ6DllLoader.txt)。
