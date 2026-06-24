# 遗迹清剿 / RuinSweep

基于 UE5 First Person 思路的**纯 C++** 最小作业 Demo。

## 功能

- 第一人称移动、跳跃、鼠标视角
- 左键射线攻击敌人
- 敌人会追击并在近距离攻击玩家
- 击败敌人得分，达到 30 分胜利

## 环境

- Unreal Engine 5.7
- Visual Studio 2022（含 C++ 游戏开发工作负载）

## 编译

```bat
"D:\Develop\UE_5.7\Engine\Build\BatchFiles\Build.bat" RuinSweepEditor Win64 Development -Project="d:\GameProject\RuinSweep\RuinSweep.uproject" -WaitMutex
```

或在 `RuinSweep.uproject` 上右键 → Generate Visual Studio project files → 用 VS 编译 `RuinSweepEditor`。

## 操作

| 按键 | 功能 |
|------|------|
| WASD | 移动 |
| 鼠标 | 视角 |
| 空格 | 跳跃 |
| 左键 | 射击 |

## 提交清单

- [x] 工程代码（本仓库）
- [ ] 资源（使用引擎内置 BasicShapes，无额外美术包）
- [ ] APK（需 Android SDK，在编辑器中 Package Project）
- [ ] 运行视频（PIE 录制即可）

## 与 ArenaCleanup 的区别

本项目为独立最小实现：无 Enhanced Input、无武器系统、无联机、无 AI 行为树，仅保留作业所需核心玩法。
