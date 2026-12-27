# 验收矩阵

对照[原始需求](../brief/ORDER.md)。工作目录为仓库根目录。下表中 Test、Controls、Gallery 等名称均为 [Run.ps1](../tools/Run.ps1) 的 Action 参数。先按[环境说明](BUILD.md)准备 UE，再用 All 执行常规回归。人工复核按 Play 启动，需从指定场景开始。自动证据只证明跑过的输入。

| 需求 | 准备和操作 | 明确通过条件 | 证据 |
|---|---|---|---|
| R01 订单 | 标题 Enter，观察起点。Test 让目标已满的订单再遇第二次烧损，另做同种子重试 | 炉温 1，库存和计数归零，六张不少一张。发生第二次烧损仍打满本炉，停机优先于交货。重试顺序、候选相同，历史清空 | [状态测试](../reference/Source/ThreeHeats/Audit.h) · [初态](../evidence/screens/Plan.png) |
| R02 单牌 | Test 遍历温度 0–6 和矿量 0–3。比对加炭、入矿、锤击及水冷 | 缺矿优先算空锤。仅有矿且温度 3–5 时锤击耗一矿降一度产一板。温度 6 不烧损，达到 7 加一次烧损并回 1，库存上限 3，水冷不低于 0 | [48 步记录](../evidence/Trace.csv) · [独立复算](../tools/Independent.py) |
| R03 换牌调序 | 017 号按 4 Q，4 5，Z，Z。换同种，再换异种。另选一张直接 Enter 两次，锁牌后试改牌。Gallery 做点击、跨牌拖动与取消 | 先变 CMHHWM，再变 CMHWHM，两次撤销回 CMHWWM 并退还机会。替换同种不扣次数，异种仅一次。首个 Enter 清选择，第二个锁住。总数始终 6 | [按键记录](../evidence/Inputs.csv) · [指针路径](../reference/Source/ThreeHeats/PointerProof.h) · [冷锤预演](../evidence/screens/Cold.png) |
| R04 执行和回收 | 017 号按 4 Q，Enter 锁牌，Enter 三次，Tab 看记录。试连打、暂停、F1 和恢复。六张结束后对照炉志再 Enter | 第三张后有一板，待抽与已弃各三。暂停和覆页时不推进。末张温度 1，关炉降到 0，带入 2 矿和 2 板。六张原序收回，改第二炉不能改写第一炉 | [锤击](../evidence/screens/Strike.png) · [结转](../evidence/screens/Carry.png) · [炉志](../evidence/screens/Journal.png) |
| R05 反馈 | Gallery 在两种画幅逐页复播。人工查看牌面、温标、三种结局、规则页和 M。Sound 另跑一次 | 每种画幅起点 1 张、成品 20 张均有内容，同组不重复。两组指针各 93 项无失败。人工需看到文字不裁切，能辨认有效温区、失误与结局。开启音效混音非零，关闭后操作仍可完成 | [宽屏](../evidence/Proof-wide.txt) · [4:3](../evidence/Proof-classic.txt) · [实测边界](../evidence/REPORT.md) |
| R06 固定试炉 | 标题 T 选择 1、2、3 各跑一次。每炉 Enter 锁牌，空格打完，有下一炉时 Enter 收回。Test 逐张对照手算，另跑负对照 | 依次交货 6 板、短缺 3 板且失温 3 次、第二炉第 3 张第二次烧损但第 6 张才停机。固定练习不能构筑或得印。故意改错首张预期时必须以 2 退出 | [正向](../evidence/Audit.txt) · [反例](../evidence/Negative.txt) · [停机](../evidence/screens/Damage.png) |
| R07 构筑深度 | G 查看未来牌。用下表逐炉换牌。Test 从 0–255 各还原一次普通解和一次金印解 | 每炉仅换一张，有效出板两次，无烧损、空锤、失温、溢矿。第三炉打完余矿 0，累计 6 板、3 印。只重复第一套练习顺序可以交货但没有金印 | [三印回执](../evidence/screens/Perfect.png) · [控制器终态](../evidence/Controller.txt) |
| R08 交接 | 解压新副本，按 BUILD 启动 Starter 和 Play，再跑 All。核对图像源和试玩卡 | 起点能看六张牌且不依赖参考工程，成品可独立操作。进程返回 0，显示 ThreeHeats All OK。试玩卡各项合计 100，源文件和授权逐项可查 | [起点](../evidence/screens/Starter.png) · [复验摘要](../evidence/Clean.txt) · [评分卡](PLAYTEST.md) · [清单](SOURCES.md) |

## 一次可操作的金印复现

从标题按 Enter 打开 017 号。以下数字均为键盘上排，按顺序点按，不同时按住。每行完成后另按 Enter 锁牌，按空格连打，等结算出现。前两次再按 Enter 进下一炉。每一炉都从上一行的顺序接着改。

| 炉 | 操作 | 锁定 | 关炉余温、余矿、累计板、累计印 |
|---|---|---|---|
| 1 | 4 Q 5 6 | CMHHMW | 0、2、2、1 |
| 2 | 2 E 1 6 3 6 | WWCHMH | 1、2、4、2 |
| 3 | 5 E 1 3 2 4 3 6 | CHHWWW | 0、0、6、3 |

一条普通交货路线更短。首炉只按 4 Q，之后三炉都锁定 CMHHWM。比较两种路线的炉志，可以看到第二炉满矿时再次入矿造成的溢出。另见[成片输入](../evidence/Film.csv)。

## 代码导航

- [牌面与初值](../reference/Source/ThreeHeats/CardBook.h) → [单牌、候选、构筑、回收与判定](../reference/Source/ThreeHeats/Furnace.h) → [输入与暂停状态](../reference/Source/ThreeHeats/Desk.h)。
- [印版与文字](../reference/Source/ThreeHeats/Press.h) → [界面](../reference/Source/ThreeHeats/Layout.h) → [UE 输入、渲染和音效](../reference/Source/ThreeHeats/ForgeHUD.cpp)。
- [规则测试](../reference/Source/ThreeHeats/Audit.h) · [控制器脚本](../reference/Source/ThreeHeats/Pilot.h) · [视口坐标测试](../reference/Source/ThreeHeats/PointerProof.h) · [截屏复播](../reference/Source/ThreeHeats/ProvePlay.h)。

对照脚本的 4,096 行只统计四种牌任意重复六次并沿用同一顺序的结果，没有抽样玩家，也没有为每次换牌估计胜率。具体输出见[实测索引](../evidence/REPORT.md)。
