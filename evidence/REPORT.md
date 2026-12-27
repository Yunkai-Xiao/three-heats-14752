# 复验索引

本页整理同机运行记录。重跑请从[环境和命令](../docs/BUILD.md)开始。各项结果对应[验收矩阵](../docs/QA.md)。

## 从规则到窗口

| 层次 | 实见 | 原始记录 |
|---|---|---|
| 编译与起点 | 独立副本依次构建起点、参考工程，All 正常退出。牌面浏览器启动成功 | [命令与摘录](Clean.txt) · [起点日志](Starter-Smoke.txt) · [起点截图](screens/Starter.png) |
| 规则 | 正常运行 18,027 次检查，0 失败。故意改错首张期望后，1 失败，外层脚本返回 2 | [正常](Audit.txt) · [故障演练](Negative.txt) |
| 固定牌序 | 三组手算共 18 + 18 + 12 步。4,096 种固定排法中，114 交货，1,477 停机，2,505 短缺，峰值 7 板。独立 Python 程序逐行复算相符 | [48 步](Trace.csv) · [4,096 行](Census.csv) |
| 控制器 | 84 次按键，含撤销、锁定、炉志、失败重试和金印。终态 6 板 3 印 | [分步输入](Inputs.csv) · [校验点](Controller.txt) |
| 两种画幅 | 每种画幅测 93 项指针行为，0 失败。42 张图片通过尺寸、内容与同组去重检查，重建后同机比对逐张一致 | [1280×720](Proof-wide.txt) · [1024×768](Proof-classic.txt) · [成品像素](Pictures.txt) · [起点像素](Starter-Pictures.txt) |
| 独立窗口 | 将 Win64 Shipping 包另行解压，禁用音频，D3D11 窗口。向游戏窗口送入按键，观察 18 个停留点，每处采 10 帧排查半帧。完成三炉交货、翻页回看、试炉停机和重试，启动进程退出码 0 | [构筑](window/02-Plan.png) · [先冷后锤](window/04-Cold.png) · [第三炉](window/09-Night3.png) · [查看炉志](window/10-Furnace.png) · [停机](window/17-Hot.png) · [重试](window/18-Retry.png) |
| 声音 | 另跑引擎混音检查，32,597 个非零样本。成片解码后双声道峰值约 0.476 | [录像](Workshop.mp4) · [22 次操作](Film.csv) · [编码检查](../tools/Film.py) |

[Trace.csv](Trace.csv) 中 heat_before、ore_before 为当张前值，heat、ore 为执行后值。仅末张的 cooled 表示关炉后温度，其他行记为 -1。plates、burns、bad_temp、dry、overflow 分别记录累计钢板、烧损、失温、空锤、溢矿。

## 读图线路

[标题](screens/Title.png) → [构筑](screens/Plan.png) → [换位后失温](screens/Cold.png) → [锤击](screens/Strike.png) → [关炉](screens/Carry.png) → [交货](screens/Delivery.png) → [炉志](screens/Journal.png)。

另可对照[固定试炉](screens/Practice.png)、[短缺](screens/Short.png)、[过热停机](screens/Damage.png)、[金印](screens/Perfect.png)、[回执](screens/Receipt.png)、[规则](screens/Handbook.png) 和 [4:3 画幅](screens/Classic.png)。仓库选录了 15 张引擎截图和 6 张窗口截图。All 可在两种画幅重建全套 42 张引擎图。

## 哪些结论不能由此推出

- [游戏录像](Workshop.mp4) 由 UE 内的控制器按脚本驱动，997 帧按 1280×720、30 fps 编码，时长 33.233 秒，约为游戏节奏的 1.25 倍。完整输入另附，画面未替换为设计稿。音效来自游戏混音。脚本检测电平、持续时间与触发偏差，未做真人听感评价。
- 指针测试调用游戏视口的命中、按下、滑动与释放逻辑。控制器与独立窗口输入均为程序送入。未实测物理鼠标、触屏、手柄或独立真人上手。
- 两次干净构建和独立窗口验证均在同一台 Windows 机器上进行。未在另一台电脑、其他 GPU、操作系统或不同 UE 小版本复测。独立窗口截图是补充，源码与开发题并不依赖打包程序。
