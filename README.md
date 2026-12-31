<div align="center">
  <picture>
    <source media="(prefers-color-scheme: dark)" srcset="docs/assets/snoworigin-logo-dark.png">
    <source media="(prefers-color-scheme: light)" srcset="docs/assets/snoworigin-logo.png">
    <img alt="SnowOrigin" src="docs/assets/snoworigin-logo.png" width="68" height="68">
  </picture>

  <h1>NeuralBand SDK &amp; SnowOrigin Studio</h1>

  **简体中文** · [English](README_EN.md)

  [![SDK](https://img.shields.io/badge/SDK-0.5.0-006E72)](CHANGELOG.md)
  [![Platform](https://img.shields.io/badge/Platform-macOS%20%7C%20Windows%20%7C%20Linux-202B31)](docs/compatibility.md)
  [![Bindings](https://img.shields.io/badge/API-Python%203.10%2B%20%7C%20C99%20%7C%20ROS%202%20Jazzy-075F9C)](sdk/README.md)
  [![Public SDK verification](https://github.com/Snow-Origin/NeuralBand-SDK/actions/workflows/verify.yml/badge.svg)](https://github.com/Snow-Origin/NeuralBand-SDK/actions/workflows/verify.yml)

  面向 **NeuralBand（16 通道表面肌电 EMG + 九轴运动数据 IMU）** 的跨平台桌面采集软件与多语言开发套件，支持实时波形可视化、数据录制及多端程序与机器人接入。
</div>

---

## 核心特性

- **开箱即用桌面端（SnowOrigin Studio）**：提供 macOS（`.dmg`）、Windows（`.exe`）、Linux（`.deb`）原生安装包，免配置 Python 环境，支持单/双手实时采集（EMG / RMS 包络 / 频谱 / SNR / IMU / 三维姿态）、数据录制、Wi-Fi 配网与固件升级。
- **闭源 C99 核心 + 多语言接入**：统一动态库核心，提供 **Python（平台 `.whl`）**、**C / C++（`wrist_sdk.h`）** 与 **ROS 2 Jazzy** 接入入口，对外直接输出解码后的标准数据。
- **五种连接与双手同步**：单设备支持蓝牙 BLE、普通 Wi-Fi（UDP）、USB 直连、BLE 接收器与 ESP-NOW 接收器；双手模式支持双 Wi-Fi 或双 USB 同步采集。
- **精准时间对齐**：支持通用四时间戳对时，普通 Wi-Fi 固件支持标准 **IEEE 1588 PTPv2**（UDP 319 / 320 对时 + UDP 3340 上报映射）统一至 UTC 时标。

> [!NOTE]
> **连接方式建议**：日常肌电采集优先推荐使用**蓝牙 BLE** 或 **Wi-Fi** 无线连接（双手默认 **Wi-Fi**）。普通 USB 数据线采集易引入工频干扰，如需使用 USB 有线采集，请联系**北京雪梦未来有限公司**购买专用定制数据线。

![NeuralBand 左右手佩戴方向与底壳区分](docs/device/pdf/assets/00-wearing-guide.png)

---

## 快速开始

### 1. 桌面软件（SnowOrigin Studio）

从对应系统安装包（macOS `.dmg` / Windows `.exe` / Linux `.deb`）安装后直接启动。完整操作见 **[SnowOrigin Studio 使用说明（PDF）](docs/studio/pdf/SnowOriginStudio使用说明.pdf)**。

<details>
<summary>预览 SnowOrigin Studio 单手、双手与 IMU 界面</summary>

![SnowOrigin Studio 单手 16 通道肌电与 3D 电极图](docs/assets/viewer.png)

![SnowOrigin Studio 双手 Wi-Fi 肌电采集界面](docs/assets/viewer-dual.png)

[查看九轴 IMU 界面](docs/assets/viewer-imu.png) · [查看固件升级界面](docs/assets/viewer-flash.png)

</details>

### 2. Python SDK

**从发布包安装对应平台 `.whl`**（Windows x64 / macOS arm64 & x86_64 / Linux x64，Python 3.10+）：

```shell
python -m pip install --find-links ./sdk/python/dist embodiedband
python examples/python/01_replay.py
```

**最小接入示例**（离线回放与实时无线采集）：

```python
from embodiedband import Band, Recorder, discover, v168

# 离线回放自检（无需设备）
with Band.replay("samples/session-01.hex") as band:
    for block in band.stream():
        if block.kind == "emg":
            uv = [v168.emg_uv(c) for c in block.values[0]]

# 实时 Wi-Fi 采集并录制 10 秒 CSV（支持 ble / wifi / usb / ble_dongle / esp_now）
devices = discover(transport="wifi", timeout=4)
with Band.connect(transport="wifi", address=devices[0].address) as band:
    with Recorder("recordings/run01", sync=True, pose=True) as rec:
        for block in band.stream(seconds=10, sync=True):
            rec.write(block)
```


### 3. C / C++ SDK

零外部依赖 C99 动态/静态库，对外暴露不透明句柄 ABI（[sdk/c/include/wrist_sdk.h](sdk/c/include/wrist_sdk.h)）：

```shell
cmake -S sdk/c -B build/c -DCMAKE_BUILD_TYPE=Release
cmake --build build/c --config Release
./build/c/wrist_replay samples/session-01.hex
```

### 4. ROS 2 Jazzy

在 Ubuntu 24.04（ROS 2 Jazzy）安装对应 Linux wheel 后构建并启动节点，发布 `emg`、`imu_raw`、`imu`、`magnetic_field`、`status` 五个话题：

```shell
colcon build --base-paths ros2
source install/setup.bash
ros2 launch embodiedband_ros dual.launch.py --show-args
```

---

## 平台与能力支持矩阵

| 入口 | 支持系统 | 连接方式 | 双设备 | 核心能力 |
| --- | --- | --- | --- | --- |
| **SnowOrigin Studio** | macOS / Windows / Linux | 蓝牙 BLE（默认）/ Wi-Fi / USB / 双接收器 | 双 Wi-Fi（默认）/ 双 USB | 波形、包络、频谱、SNR、3D 姿态、CSV 录制、配网与固件升级 |
| **Python SDK** | macOS / Windows / Linux（x64 & Apple Silicon） | 全部 5 种链路（支持离线回放） | 双 Wi-Fi / 双 USB | 设备发现、流式采集、时间同步、质量检查、CSV 录制 |
| **C / C++ SDK** | macOS / Windows / Linux | USB（Linux 参考）/ 无线回调接入 | 多会话实例 | 零依赖 C99 核心库、Pull/Drain 批量样本输出、单位换算 |
| **ROS 2 Jazzy** | Ubuntu 24.04 | 全部 5 种链路 / 回放 | 双 Wi-Fi / 双 USB | 5 类标准与原始话题、`rosbag2` 录放、双设备启动文件 |

> 参考硬件：NeuralBand V1.68 · 参考固件：0.3.7 · SDK：0.5.0。详细验证状态见 [兼容范围](docs/compatibility.md)。

---

## 仓库目录结构

```text
EmbodiedBand-SDK/
├── apps/studio/        # SnowOrigin Studio 跨平台桌面软件（Tauri v2 + React + Sidecar）
├── sdk/c/              # C99 核心动态库源码、公开 ABI 头文件（wrist_sdk.h）与 CTest
├── sdk/python/         # Python ctypes 薄封装包、平台 wheel 构建脚本与单元测试
├── ros2/               # ROS 2 Jazzy 功能包（embodiedband_ros）与测试
├── examples/python/    # 01–07 递进式采集、录制、重连、双设备与动作对照示例
├── samples/            # 离线回放样本与 CSV 样例（emg.csv / imu.csv）
├── docs/               # 官方 PDF 手册、操作 SOP、协议文档与兼容矩阵
└── tools/              # 发布包构建与完整性校验脚本
```

---

## 文档中心

**官方手册（PDF）**
- **[NeuralBand 设备使用说明（PDF）](docs/device/pdf/NeuralBand设备使用说明.pdf)** — 传感器与接口参数、佩戴指南、按键与指示灯速查、无线连接与充电关机
- **[SnowOrigin Studio 使用说明（PDF）](docs/studio/pdf/SnowOriginStudio使用说明.pdf)** — 桌面软件安装、连接、实时采集、录制导出与设备管理
- **[NeuralBand 接入与通讯协议（PDF）](docs/protocol/pdf/NeuralBand通讯协议.pdf)** — 网络与端口要求、解码后数据模型、单位换算、Wi-Fi PTP 对时与 SDK 接入

| 分类 | 文档入口 |
| --- | --- |
| **上手与排障** | [全部文档索引](docs/README.md) · [快速开始](docs/quick-start.md) · [五种连接方式](docs/sop/connection.md) · [双手录制](docs/sop/dual-recording.md) · [故障排查](docs/sop/troubleshooting.md) |
| **SDK 与数据** | [SDK 总览](sdk/README.md) · [Python SDK](sdk/python/README.md) · [C / C++ SDK](sdk/c/README.md) · [ROS 2](ros2/README.md) · [七个 Python 示例](examples/python/README.md) · [CSV 字段与电极](docs/data-files.md) |
| **版本与发布** | [兼容范围](docs/compatibility.md) · [下载与校验](docs/release.md) · [更新记录](CHANGELOG.md) |
