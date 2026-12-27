# 编译、运行与复验

## 实测环境

Windows x64，Unreal Engine **5.9.0** 安装版，CL 61469031。Editor Development，命令行使用 UnrealEditor-Cmd.exe 加 -game。两个工程共用引擎 Entry 空地图、Enhanced Input、Canvas、Slate 字体和 AudioMixer。渲染使用 D3D11。C++ 工程不需下载插件、美术包或地图。演示截图均来自游戏。

- Visual Studio 2022 Build Tools，MSVC v143，工具链 14.44.35226，Windows SDK 10.0.26100.0。UnrealBuildTool 使用引擎随附的 .NET 10。
- 安装 Windows C++ 工具和完整 .NET Framework SDK。实机为 NETFXSDK 4.6.2，通过已有 UE_SDKS_ROOT 下的 HostWin64/Win64/Windows Kits/NETFXSDK/4.6.2 提供。一般可从 VS Installer 选 .NET Framework 4.8 或 4.8.1 SDK，确保有 mscoree.h 和 x64 导入库，此组合未在本次实机复测。只有运行时不够。
- Windows PowerShell 5.1，使用内置 System.Drawing 做画面检查。仅逻辑回归可用 NullRHI。画面、输入测试需有可用的 D3D11 设备和图形会话，音效测试还需混音器可用。
- 编译、游戏和常规回归无需 Node.js、Python 或用户账号。请使用已安装并获许可的 UE。两个目录模块同名，只可独立打开，不要合并 Source。切换版本或重新编译前退出正在运行的对应 Editor 或游戏窗口。

## 启动

完整解压工程。在仓库根目录打开 PowerShell，路径尽量短。默认从 UE_ROOT、Epic 安装注册表和常见安装位置找引擎。也可以给每条命令附加 `-Engine "引擎根目录"`。引擎根目录的下一层为 Engine。启动器不写注册表，不替你改执行策略或安装工具。

```powershell
powershell.exe -NoProfile -File .\tools\Run.ps1 -Action Play
powershell.exe -NoProfile -File .\tools\Run.ps1 -Action Starter
powershell.exe -NoProfile -File .\tools\Run.ps1 -Action Test
powershell.exe -NoProfile -File .\tools\Run.ps1 -Action All
$LASTEXITCODE
```

也可双击根目录的 Play.cmd、Starter.cmd 或 Test.cmd。每次首次运行会调用 Build.bat，编译完成才启动游戏或测试。首次准备着色器可能需要数分钟。源码仓库不包含任何引擎二进制文件。

| Action | 目标与通过条件 |
|---|---|
| Build | 依次编译独立的 starter 和 reference |
| Starter | 可用左右键检查六个位置，Esc 退出 |
| Play | 标题开始，按 Enter 接单，按 Esc 调出菜单 |
| Test | 参考逻辑、手算样例、固定穷举和换牌路线，输出 FORGE TEST PASS |
| Controls | 在参考工程发送 84 次控制器按键，要求最终盖印 3 次、成板 6 块 |
| Gallery | 两种画幅拍摄 42 张图，同时在参考工程做指针路径测试 |
| All | 编译两工程，启动起点冒烟、逻辑、控制器、两种画幅和指针测试。最后显示 ThreeHeats All OK 且进程返回 0 |
| Sound | 引擎混音录制，检查缓冲中有非零信号。单独执行，不改变系统音量 |
| Film | 确定性操作录像，写出 997 帧 PNG、操作表和音效。预留至少 1 GB 可写空间 |

构建成功后可临时加 -NoBuild 复用已有编译结果。更换源码、引擎版本或目录后请移除此选项。每次验收都生成新日志并要求输出时间晚于本轮启动。日志位于对应工程的 Saved，脚本只读取本轮日志。

## 可证伪性

运行这条对照命令时，首炉第一张 C 的预期温度被故意设为 5。实际应是 4。回归必须报错并返回 2。该参数不改变游戏规则。之后重跑正常 Test 恢复 Saved 中的正向记录。

```powershell
powershell.exe -NoProfile -File .\tools\Run.ps1 -Action Test -NegativeControl
$LASTEXITCODE
powershell.exe -NoProfile -File .\tools\Run.ps1 -Action Test
```

如果有 Python 3.10+，再用独立脚本对照手算和所有牌序。该脚本只用标准库，不读取 C++ 规则。

```powershell
python .\tools\Independent.py
python .\tools\Independent.py .\evidence
```

第一条检查刚运行的引擎结果。第二条检查随附的证据。两者都应显示 48 个实际步骤、4,096 行和峰值 7。切勿使用 -O 关闭断言。

## 画面与音效

Gallery 在 starter/Saved 和 reference/Saved 写出 1280×720 PNG，在两处 Saved/Classic 中写出 1024×768 PNG。4:3 的图像上下各有 96 像素黑边。检查固定逻辑状态、文件时效、画幅、颜色丰富度、同组图像去重和文字区域前景采样。不同设备上的抗锯齿、字体栅格和颜色管理可能不同，程序不把文件哈希相等作为异机通过条件。指针回归从视口坐标走实际桌面命中、按下、移动和松开逻辑，未模拟物理鼠标硬件。

可选的 Film 录制使用参考工程中的 Pilot.h，而非手工搭出游戏画面。输出在 reference/Saved/Film、Film.csv 和 BouncedWavFiles/Film.wav。Film.csv 的 frame 是每次按键观察段的末帧，按键在该段开头注入。录制逻辑按每帧 1/24 秒推进，本机非实时混音每秒对应 30 张画面。成片按 30 fps 顺序保留全部帧，播放节奏约为游戏的 1.25 倍。时间来自控制器事件与实际混音起点测量，未编排背景音乐。编码器在音画偏差超过 30 毫秒时中止。

```powershell
powershell.exe -NoProfile -File .\tools\Run.ps1 -Action Film
python .\tools\Film.py
```

可选编码依赖的实测版本列于 [来源清单](SOURCES.md)。写入 reference/Saved/Workshop.mp4。若有上一轮额外帧，请保留所需输出后换空白副本重试。

## 常见问题

- 找不到工具链时先查看 Build.bat 上方的 SDK 与编译器信息，再核对引擎目录及 NETFXSDK 头文件。请勿把他人本机缓存复制进工程。
- 游戏启动后仅有空地图，先看 DefaultEngine.ini 中的 ForgeMode 是否生效，再看本工程 Content/Print 是否有九份 PNG。字体来自已安装引擎的 Slate/Fonts/DroidSansFallback.ttf。
- 只有压缩包或仓库网页时，先完整解压或检出。不要只下载 .uproject。若所在环境禁止脚本，应遵循本机管理规则，在允许的开发环境中按上述方式执行。
- 公开源码可以直接使用 Editor 的 -game 入口。若另行用本机 RunUAT 打包，使用 **reference** 的独立副本，Win64 Shipping、Entry 地图、pak、CJK 和项目已有的 Print 目录配置。打包可能生成本地配置，不要提交这些自动生成内容。
