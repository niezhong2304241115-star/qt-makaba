# qt-makaba — 组智能座舱

基于 **Qt (C++)** 开发的智能座舱仪表盘系统，包含真实仪表盘模拟和仿真器两大模块。

## 项目结构

```
qt-makaba/
├── dashboard/          # 仪表盘主程序
│   ├── speedometer     # 速度表
│   ├── rpmgauge        # 转速表
│   ├── fuelgauge       # 油量表
│   ├── tempgauge       # 水温表
│   ├── turnindicator   # 转向指示灯
│   ├── warninglights   # 警示灯系统
│   ├── warningsoundsystem # 声音警告系统
│   └── networkclient   # 网络通信客户端
└── final_simulator/    # 仿真器
```

## 功能特性

- 🚗 实时车速、转速、油量、水温显示
- 💡 转向指示灯动画
- ⚠️ 多级警示灯系统（含声音告警）
- 🌐 基于 TCP/网络的仪表数据通信
- 🖥️ 独立的仿真器用于测试

## 构建要求

- **Qt 5.15+**（含 `widgets`, `network`, `multimedia` 模块）
- C++17 兼容编译器（MSVC / GCC / Clang）

## 快速开始

```bash
# 克隆仓库
git clone https://github.com/niezhong2304241115-star/qt-makaba.git
cd qt-makaba

# 使用 Qt Creator 打开 .pro 文件编译
# 或命令行编译：
mkdir build && cd build
qmake ../dashboard/dashboard.pro
make
```

## 许可

本项目基于 MIT 许可证开源。
