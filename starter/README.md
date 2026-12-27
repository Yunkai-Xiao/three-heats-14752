# 起点 / 牌面样板

打开本目录的 ThreeHeats.uproject，或在仓库顶层双击 Starter.cmd。启动方式见 [环境说明](../docs/BUILD.md)。

看到六张牌后，用左右键查看每个位置的记号、牌名和效果，Esc 退出。本工程独立编译，不导入 reference 目录。题面中的三组试炉数据仅用于测试，默认顺序是 CMHWWM。

| 输入 | 用途 |
|---|---|
| [CardBook.h](Source/ThreeHeats/CardBook.h) | 牌面、六格牌组、库存字段与初值 |
| [Press.h](Source/ThreeHeats/Press.h) | 本地印版、排版、工坊、炉工与卡面绘制方法 |
| [ForgeHUD.cpp](Source/ThreeHeats/ForgeHUD.cpp) | 最小的按键、绘制和截图入口，可替换 |
| [Content/Print](Content/Print/) | 四张牌、工坊背景、火苗、两帧炉工、八个标记的图集 |
| [Config](Config/) | 使用引擎自带 Entry 空图，指向本地 ForgeMode |

先给卡牌效果写输入和预期值，再实现一整炉的回收、构筑和跨炉结算。请自行实现牌桌状态、候选、手牌编辑、逐牌执行、炉志、重试、音效与验收，保留独立的启动方式。

只发起始材料时，维持 starter、brief、docs、tools 的原目录层级。tools 中只需 Run.ps1。附 Starter.cmd、来源清单和许可，不给参考工程、实测日志或通关输入。
