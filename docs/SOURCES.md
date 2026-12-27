# 来源、版本与适用范围

制作标识为 **Playcheck-d10924**。本题在 AI 辅助下完成，设计、实现、绘制、复验的经过见[开发与试玩记录](NOTES.md)。以下按文件区分随题内容和仅在本机使用的工具。授权范围见[原创材料许可](../LICENSE.md)。

## 随题原件

| 原件 | 生成与用途 |
|---|---|
| [需求](../brief/ORDER.md)、[试玩卡](PLAYTEST.md)、[验收矩阵](QA.md) | 为本题虚构港口夜班、数值、流程、测试期望和评分标准 |
| [起始源码](../starter/Source/) 和 [成品源码](../reference/Source/)，各自的 Config 和工程描述 | 本题独立实现。起点和成品有意共用牌面数据、印版和项目配置。使用引擎公开接口，未附引擎源码 |
| [Illustrations.mjs](../tools/Illustrations.mjs) 与 [prints](../prints/) | 本题自制矢量路径、色板和纹理，源稿没有外部字体、位图或网络引用 |
| [起点印版](../starter/Content/Print/) 与 [成品印版](../reference/Content/Print/) | 同一组九张自制透明或不透明 PNG，保留同名 SVG。两个工程各持一份，可分别运行 |
| [ForgeHUD.cpp](../reference/Source/ThreeHeats/ForgeHUD.cpp) 内的 Contact | 本题合成的短促翻牌、锁扣、炉火、矿石、金属和水汽效果。通过 UE 播放，无采样库、语音或背景音乐 |
| [工具](../tools/) 和 [实测证据](../evidence/REPORT.md) | 本题编写的脚本、运行数据、自制游戏的渲染截图与录屏。记录使用虚构订单和预设操作，无玩家个人资料 |

### 印版复做

1. 如只想改一张牌，可直接编辑 [Coal](../prints/Coal.svg)、[Ore](../prints/Ore.svg)、[Hammer](../prints/Hammer.svg) 或 [Water](../prints/Water.svg) 的 SVG。画面另用 [Workshop](../prints/Workshop.svg)、[Fire](../prints/Fire.svg)、[Keeper0](../prints/Keeper0.svg)、[Keeper1](../prints/Keeper1.svg) 与 [Marks](../prints/Marks.svg)。
2. 要从制图程序重建全套，在副本根目录运行 `node tools/Illustrations.mjs`。这会覆盖同名 SVG，请另存手改稿。仅依赖 Node 内置模块。
3. 用本地 Chromium 浏览器打开 [Press.html](../tools/Press.html)，选择九张工程原稿，逐项保存同名 PNG，保留尺寸和透明度。将 PNG 复制到要修改的工程 Content/Print。若要保持题面一致，同步更新两个目录。重新运行 Gallery 看实际牌面。

## 仅作运行或制作依赖

| 名称和实测版本 | 作用和来源 |
|---|---|
| Unreal Engine 5.9.0，CL 61469031 | [Epic Games](https://www.unrealengine.com/) 安装版，[引擎许可](https://www.unrealengine.com/eula/unrealengine)。使用 Entry 地图、Slate、Canvas、AudioMixer 和引擎自带的 DroidSansFallback 中文字形。仓库没有地图包、字库、引擎、编辑器或预编译模块 |
| Windows x64，Visual Studio 2022 Build Tools，MSVC 14.44.35226，SDK 10.0.26100.0，NETFXSDK 4.6.2，Windows PowerShell 5.1 | [Microsoft 编译工具](https://visualstudio.microsoft.com/downloads/) 与 [Windows SDK](https://developer.microsoft.com/windows/downloads/windows-sdk/)，详细配置见[环境](BUILD.md) |
| Node.js 24.22.3 与 Chromium 的 SVG、Canvas 功能 | 只用于重制插图。[Node.js](https://nodejs.org/) · [Chromium](https://www.chromium.org/) |
| Python 3.12.10 | [Python](https://www.python.org/) 标准库运行独立复算。正常玩和执行 All 无需安装 |
| PyAV 18.0.0、NumPy 2.1.1、Pillow 10.4.0 | 仅重制 MP4 时安装。[PyAV](https://pypi.org/project/av/18.0.0/) · [NumPy](https://pypi.org/project/numpy/2.1.1/) · [Pillow](https://pypi.org/project/pillow/10.4.0/)。随题提供自己的编码脚本与成片，不含编解码库 |

无外购美术、市场插件、外部图片、转录乐曲或客户文件。若用于训练，推荐从题面、原创代码、SVG、PNG、合成记录、试玩规则和评测脚本构建题集。运行所需的引擎、SDK、字体、系统、工具和可选打包程序均不属于原创授权对象，勿从运行包提取第三方部件作为训练原料。
