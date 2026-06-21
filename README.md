# 🚗 qt-makaba — 组智能座舱

<p align="center">
  <img src="https://img.shields.io/badge/Qt-5.15%2B-41CD52?style=for-the-badge&logo=qt&logoColor=white" alt="Qt Version">
  <img src="https://img.shields.io/badge/C%2B%2B-17-00599C?style=for-the-badge&logo=c%2B%2B&logoColor=white" alt="C++17">
  <img src="https://img.shields.io/badge/license-MIT-green?style=for-the-badge" alt="MIT License">
  <img src="https://img.shields.io/badge/platform-Windows%20%7C%20Linux%20%7C%20macOS-lightgrey?style=for-the-badge" alt="Platform">
  <img src="https://img.shields.io/badge/status-production%20ready-brightgreen?style=for-the-badge" alt="Status">
</p>

<p align="center">
  <b>🏆 基于 Qt (C++) 的现代化智能座舱仪表盘系统</b><br>
  高仿真汽车仪表盘 + 独立仿真器 · 实时数据通信 · 多级警报系统
</p>

<p align="center">
  <a href="#-核心功能">功能</a> •
  <a href="#-项目架构">架构</a> •
  <a href="#-快速上手">快速上手</a> •
  <a href="#-技术栈">技术栈</a> •
  <a href="#-预览">预览</a> •
  <a href="#-贡献指南">贡献</a>
</p>

---

## ✨ 核心功能

| 功能 | 说明 |
|------|------|
| 🎯 **实时仪表盘** | 速度表、转速表、油量表、水温表 — 流畅动画，真实驾驶体验 |
| 💡 **智能指示灯** | 左右转向灯动画、多级报警灯，状态一目了然 |
| 🔊 **声音预警系统** | 多类型声音警报（ABS、气囊、刹车、电池、发动机等） |
| 🌐 **网络通信** | 基于 TCP 协议的仪表数据远程传输，支持分布式部署 |
| 🧪 **独立仿真器** | 脱离实车环境模拟仪表数据输入，方便开发与测试 |
| ⚙️ **模块化架构** | 每个仪表组件独立封装，易于扩展和维护 |

---

## 🏗️ 项目架构

```
qt-makaba/
├── 📁 dashboard/                    # 仪表盘主程序
│   ├── 📄 main.cpp                 # 程序入口
│   ├── 📄 mainwindow.h/cpp         # 主窗口框架
│   ├── 📄 speedometer.h/cpp        # ⏱ 速度表
│   ├── 📄 rpmgauge.h/cpp           # 🔄 转速表
│   ├── 📄 fuelgauge.h/cpp          # ⛽ 油量表
│   ├── 📄 tempgauge.h/cpp          # 🌡️ 水温表
│   ├── 📄 turnindicator.h/cpp      # 💡 转向指示灯
│   ├── 📄 warninglights.h/cpp      # ⚠️ 警示灯系统
│   ├── 📄 warningsoundsystem.h/cpp # 🔊 声音警报系统
│   ├── 📄 networkclient.h/cpp      # 🌐 TCP 网络客户端
│   ├── 🖼️ images/                  # 仪表盘资源图片
│   ├── 🎵 sounds/                  # 警报音效资源
│   └── 📄 dashboard.pro            # Qt 项目文件
└── 📁 final_simulator/              # 仿真器
    ├── 📄 simulator.h/cpp          # 仿真器逻辑
    ├── 📄 main.cpp                 # 仿真器入口
    └── 📄 final_simulator.pro      # Qt 项目文件
```

### 架构图

```
┌─────────────────────────────────────────────────────────────┐
│                    🚗 dashboard (仪表盘)                      │
│                                                             │
│  ┌──────────┐  ┌────────┐  ┌────────┐  ┌─────────────────┐ │
│  │Speedometer│  │RpmGauge│  │FuelGauge│  │   TempGauge    │ │
│  └─────┬────┘  └───┬────┘  └────┬───┘  └────────┬────────┘ │
│        └──────────┐│││──────────┘               │          │
│                   ▼▼▼▼▼                          │          │
│           ┌──────────────┐              ┌─────────┴───────┐ │
│           │ TurnIndicator │              │  WarningLights  │ │
│           └──────┬───────┘              └────────┬────────┘ │
│                  │                              │          │
│                  └──────┬───────────────────────┘          │
│                         ▼                                  │
│              ┌─────────────────────┐                       │
│              │ WarningSoundSystem  │                        │
│              └─────────┬───────────┘                       │
│                        │                                    │
│              ┌─────────┴───────────┐                       │
│              │   NetworkClient     │◄── TCP/IP ──┐         │
│              └─────────────────────┘            │          │
└─────────────────────────────────────────────────┼──────────┘
                                                  │
┌─────────────────────────────────────────────────┼──────────┐
│           🧪 final_simulator (仿真器)             │          │
│                                                  │          │
│              ┌──────────────────────┐            │          │
│              │     Simulator       │─────────────┘          │
│              │  (模拟车速/转速等数据) │                         │
│              └──────────────────────┘                       │
└────────────────────────────────────────────────────────────┘
```

---

## 🖼️ 预览

> 🖼️ *仪表盘截图待添加 — 欢迎贡献!*

| 模块 | 预览 |
|------|------|
| 主仪表盘 | 速度/转速/油量/水温同屏显示 |
| 警示系统 | 多级 LED 警示灯 + 语音报警 |
| 仿真器 | 独立窗口模拟实车数据输入 |

---

## 🚀 快速上手

### 环境要求

| 依赖 | 版本 |
|------|------|
| [Qt](https://www.qt.io/download) | 5.15+（需 `widgets`, `network`, `multimedia` 模块） |
| 编译器 | MSVC 2019+ / GCC 8+ / Clang 10+（支持 C++17） |
| CMake | 可选（也可用 qmake） |

### 构建步骤

#### 方式一：Qt Creator（推荐）

```bash
# 1. 克隆仓库
git clone https://github.com/niezhong2304241115-star/qt-makaba.git
cd qt-makaba

# 2. 用 Qt Creator 打开 .pro 文件
#    分别打开：
#    - dashboard/dashboard.pro  → 编译仪表盘
#    - final_simulator/final_simulator.pro  → 编译仿真器
#
# 3. 按 Ctrl+R（或点击运行）即可启动
```

#### 方式二：命令行

```bash
# 克隆仓库
git clone https://github.com/niezhong2304241115-star/qt-makaba.git
cd qt-makaba

# 编译仪表盘
mkdir -p build/dashboard && cd build/dashboard
qmake ../../dashboard/dashboard.pro
make -j$(nproc)

# 编译仿真器
mkdir -p ../simulator && cd ../simulator
qmake ../../final_simulator/final_simulator.pro
make -j$(nproc)
```

### 运行

```bash
# 启动仿真器（先）
./build/simulator/final_simulator &

# 启动仪表盘（后）
./build/dashboard/dashboard
```

---

## 🛠️ 技术栈

<p align="center">
  <img src="https://img.shields.io/badge/Qt_Framework-41CD52?style=flat-square&logo=qt&logoColor=white" height="28">
  <img src="https://img.shields.io/badge/C%2B%2B17-00599C?style=flat-square&logo=c%2B%2B&logoColor=white" height="28">
  <img src="https://img.shields.io/badge/TCP%2FIP_Networking-0078D4?style=flat-square&logo=internetexplorer&logoColor=white" height="28">
  <img src="https://img.shields.io/badge/Multimedia_Audio-FF6F00?style=flat-square&logo=audacity&logoColor=white" height="28">
  <img src="https://img.shields.io/badge/QPainter-8B5CF6?style=flat-square&logo=qt&logoColor=white" height="28">
  <img src="https://img.shields.io/badge/GitHub_Actions-2088FF?style=flat-square&logo=githubactions&logoColor=white" height="28">
</p>

| 技术 | 用途 |
|------|------|
| **Qt Widgets** | 跨平台 GUI 框架，自定义仪表盘控件绘制 |
| **QPainter** | 自定义 2D 绘图（速度表指针、刻度盘动画等） |
| **QTcpSocket** | 基于 TCP 协议的实时仪表数据通信 |
| **QMultimedia** | 多通道声音警报播放 |
| **QRC 资源系统** | 图片与音效资源统一管理 |
| **C++17** | 现代 C++ 标准，确保代码质量和性能 |

---

## 📂 项目亮点

### 1. 🎨 自定义 QPainter 仪表盘
所有仪表（速度、转速、油量、水温）均通过 `QPainter` 自定义绘制，非静态图片拼接，支持：

- ✅ 平滑指针动画
- ✅ 动态刻度盘
- ✅ 颜色渐变指示区域
- ✅ 自动缩放适应窗口

### 2. 🔊 多通道声学预警系统
- ✅ 7 种不同类型警报音效（ABS、气囊、刹车、电池、发动机、机油、水温）
- ✅ 并发声音混合播放
- ✅ 按优先级分组报警

### 3. 🌐 网络化架构
- ✅ TCP 客户端/服务器通信
- ✅ 实时数据流推送
- ✅ 支持远程数据注入（适用于 HIL 测试）

### 4. 🧪 独立仿真器
- ✅ 脱离实车硬件进行开发和测试
- ✅ 模拟车速、转速、油量等传感器数据
- ✅ 加速开发迭代，无需硬件依赖

---

## 🤝 贡献指南

欢迎任何形式的贡献！请先阅读 [CONTRIBUTING.md](./CONTRIBUTING.md)。

### 贡献方式

- 🐛 **报告 Bug** — 提交 [Issue](https://github.com/niezhong2304241115-star/qt-makaba/issues)
- 💡 **功能建议** — 提交 Feature Request
- 📖 **完善文档** — 改进 README 或添加注释
- 🔧 **提交代码** — Fork 仓库 → 创建分支 → 提交 PR

---

## 📄 许可

本项目基于 **MIT 许可证** 开源 — 查看 [LICENSE](./LICENSE) 了解详情。

```
MIT License
Copyright (c) 2026 niezhong2304241115-star

允许任何个人或组织自由使用、复制、修改、合并、出版、分发、再许可
和/或销售本软件副本，但需保留上述版权声明。
```

---

<p align="center">
  <sub>Built with ❤️ using Qt & C++17</sub><br>
  <sub>⭐ 如果这个项目对你有帮助，欢迎点个 Star!</sub>
</p>

<p align="center">
  <a href="https://github.com/niezhong2304241115-star/qt-makaba">
    <img src="https://img.shields.io/github/stars/niezhong2304241115-star/qt-makaba?style=social" alt="Stars">
  </a>
  <a href="https://github.com/niezhong2304241115-star/qt-makaba/fork">
    <img src="https://img.shields.io/github/forks/niezhong2304241115-star/qt-makaba?style=social" alt="Forks">
  </a>
</p>
