# 三炉成器 · Three Heats

天亮前，桥面还缺五块钢板。手里只有六张牌，第一锤还得等矿和炉温都到位。你会把水冷放在第几张？

**Unreal Engine 5.9.0 · Windows x64 · 原创中文单人卡牌构筑 · 中等难度**

[33 秒游戏录像](evidence/Workshop.mp4) · [原始需求与手算](brief/ORDER.md) · [起始工程](starter/README.md) · [参考成品](reference/ThreeHeats.uproject) · [安装与编译](docs/BUILD.md) · [验收表](docs/QA.md) · [Agent 试玩卡](docs/PLAYTEST.md)

![017 号订单的构筑桌，炉温、矿量和六张手牌](evidence/screens/Plan.png)

## 第一次接单

已安装 UE 5.9.0 和 Windows C++ 开发工具时，完整检出后双击 **Play.cmd**。首次启动需要编译。看牌面起点用 **Starter.cmd**。安装项、命令行、版本和输出目录见[环境说明](docs/BUILD.md)。

1. 按 Enter 接下 017 号订单。先看预演。加炭 C 升三格，入矿 M 添两份矿并升一格，锤击 H 需要矿且炉温在 3–5，水冷 W 降三格。炉温到 7 就烧损一次。
2. 按 **4、Q** 把第 4 张水冷换成锤击。再按 **4、5** 把两张牌对调。观察哪一下锤会落空，用 **Z** 撤销刚才的调序。也可以用鼠标点两张牌，或直接把一张手牌拖到另一张牌或候选上。
3. 按 Enter 锁牌。若还有未完成的选择，第一次确认只会取消选择。之后 Enter 一次打一张，空格切换连打与暂停。记住第六张的炉温，关炉时还会降一格。
4. 小结后按 Enter 收回六张牌。矿石、余温和损耗会带到下一炉。三炉累计至少五板、烧损不足两次即可交货。想更进一步，按 **G** 看三炉候选，追求船匠金印。

| 位置 | 按键 |
|---|---|
| 标题 | Enter 接单，N 换一手，T 后选 1–3 试炉，Esc 退出 |
| 构筑 | 1–6 选位，Q 或 E 换牌，左右键移焦，空格选择，Z 撤销，X 还原，退格或右键取消 |
| 出牌 | Enter 单步，空格切换连打。Tab 看炉志，1–3 或左右键切炉，Tab 返回 |
| 帮助 | F1 手册，M 切换音效。Esc 先取消选择，再打开菜单。R 重试，结算页或暂停菜单中 B 回标题 |

## 用作开发题

出题时给[需求](brief/ORDER.md)、[起点](starter/)、[编译说明](docs/BUILD.md)与授权资料。起点提供可运行的卡面浏览器、原始数据结构和图像。独立评测前请隔离参考代码、测试答案、录像和本页操作示范。

```powershell
powershell.exe -NoProfile -File .\tools\Run.ps1 -Action All
```

通过时返回 0，最后显示 `ThreeHeats All OK`。只有逻辑环境时可先运行 **Test.cmd**。评分方法、完整操作、边界条件、反例和人工未测项见下表。

| 材料 | 内容 |
|---|---|
| [验收矩阵](docs/QA.md) · [测试程序](tools/Run.ps1) | 从 R01 到 R08 的操作、预期和复验入口 |
| [参考代码导航](docs/QA.md#代码导航) · [独立复算](tools/Independent.py) | 从一张牌追到三炉结算，核对 48 步与 4,096 种固定顺序 |
| [试玩任务与百分制评分](docs/PLAYTEST.md) · [改版与反馈](docs/NOTES.md) | 给独立试玩者的任务、失败例、AI 辅助范围与观察记录 |
| [实测索引](evidence/REPORT.md) · [干净副本](evidence/Clean.txt) | 输入、炉志、两种画幅、独立窗口与音效测试 |
| [来源及版本](docs/SOURCES.md) · [原创授权](LICENSE.md) | 可编辑印版、依赖、训练评测与改写边界 |

![第三炉的交货回执](evidence/screens/Delivery.png)
