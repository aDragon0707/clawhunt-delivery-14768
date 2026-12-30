# DELIVERY — #14768 冰原温室（FrostCircuit）

## 实际结果

2026-12-30 实际 UE5.9 Windows 原生验证已通过，独立视觉亲验 ≥80 放行。两套工程编译、原生规则回放、Windows打包与实机运行均exit0，18张唯一实机原图。3圈24/24电芯，剩23.6秒、罚时0、领先1080m胜局及超时失败判定均通过。

- [可编辑起始工程](Starter/FrostCircuitStarter/FrostCircuitStarter.uproject)
- [可玩参考工程](Reference/FrostCircuit/FrostCircuit.uproject)
- [需求原文](Original.md) · [来源说明](Rights.md) · [重新构建脚本](Verify/RebuildNative.ps1)
- [真实输入/打包/测试索引](Evidence/NativeIndex.json) · [最终运行退出](Evidence/Play/exit.json) · [UE原生规则结果](Evidence/tests/Report/index.json) · [完整实机原图](Evidence/Frames) · [文件哈希与去敏清单](Evidence/Manifest.json)。

## 如何运行、复验和构建

安装合法 UE 5.6（兼容原 UE5.9 工程结构）、Visual Studio 2022 17.14+ 或 Visual Studio 2026 18.0+ 的适用 C++ 工具链、Windows SDK 10.0.22621 或以上、.NET Framework 4.8 SDK。以参考工程 .uproject 打开编辑器，点击 Play，按画面底栏键位开始、试玩。可在 UE Automation 测试中运行 Arcade.FrostCircuit.RulesReplay。Windows PowerShell 从仓库根目录执行：
    
    powershell -NoProfile -File Verify/RebuildNative.ps1 -EngineRoot "<UnrealEngineRoot>"

替换为本机实际引擎安装路径。相对路径脚本按已验证的原生构建参数整理，已经执行并有回执的是 Evidence 中记录的原始构建/测试，而非声称这个发布副本已重新下载复跑。Windows 打包成功后，在 LocalBuild/Archive/Windows 启动 FrostCircuit.exe。

## Windows 成品公开边界

原始Windows包已真实打包并完整游戏实测，原始EXE/PAK的哈希、字节和运行回执在 NativeIndex 中。因原始编译产物内有本机工程路径，按交付方要求，**原始 EXE/PDB/PAK 不随公共仓库、也不随 Release 公开**。源码参考工程可编辑、Play及重新打包；没有附独立可下载EXE。临时缓存和调试符号不入仓。保留本地原始文件，公开日志仅对绝对本机路径和个人标识去敏；清单记录原件及副本各自SHA-256，不把去敏副本冒充原始。截图原图未改。

所述视觉亲验不等于买家验收或回款。
## 强制检查点与越线复位补全及 UE 5.6 原生复验（2026-12-30）

1. **区分必经强制检查点与可漏电芯**：在 `Reference/FrostCircuit/Source/FrostCircuit/Game.h` 中明确将每圈第 4、8 号区段（`sector % 4 == 3`，3 圈共 6 处半圈/终点门）设为**必经强制检查点**（`isMandatoryCheckpoint`），越出检查点走廊（`|side| > 46`）计 `missedCheckpoints` 并重置回该区段前（不可跳过）；其余区段电芯为可漏电芯（漏电芯罚 125 帧与降温，区段照常推进，3 圈 24 枚电芯保留 20 败 / ≥21 胜规则）。
2. **补齐逆向、抄近道与越线复位对照**：
   - 逆向检测：静止倒车与里程倒退均计 `wrongWay` 并钳制里程进度；
   - 抄近道拦截：试图跨区段跳门计 `shortcutRejects` 并罚时重置回当前区段前；
   - 越线复位：严重越出赛道（`|side| > 58`）计 `lineResets` 并重置回赛道中心与清零侧滑；
   - 有效圈计时：仅按序通过 6/6 强制检查点完成 3/3 有效圈、电芯 ≥21、未超时且领先对手才判胜。
3. **双层原生复验全部退出码 0**：
   - 独立 C++ 规则测试（`Verify/check.cpp`，MSVC C++17）：**21/21 PASS**，日志见 `Evidence/ue56/cpp_checks.txt`。
   - **Unreal Engine 5.6 原生双工程编译与自动化测试**：`FrostCircuitStarterEditor` 与 `FrostCircuitEditor` 均原生编译退出码 0；`UnrealEditor-Cmd.exe` 运行 `Arcade.FrostCircuit.RulesReplay`（21 项断言）**succeeded=1, failed=0**，回执见 `Evidence/ue56/automation_index.json` 与 `Evidence/ue56/summary.json`。
4. **来源与校验补齐**：更新 `Rights.md`，新增逐文件 `SOURCES.csv` 与 `SHA256SUMS.txt`。
