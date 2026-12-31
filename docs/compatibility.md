# 兼容范围

**简体中文** · [English](compatibility_EN.md)

[首页](../README.md) · [协议总览](protocol/README.md) · [实机验收清单](sop/hw-acceptance.md)

![SnowOrigin Studio、Python、ROS 2 均提供五种连接，日常优先推荐无线连接](assets/paths.svg)

SDK **0.5.0** 对照 NeuralBand **V1.68** 设备固件 **0.3.7** 的通信协议开发。0.3.7 是参考版本，尚未确定最低兼容固件。查看[机器可读矩阵](compatibility.json)和[版本发布说明](release.md)。

| 组合 | 当前范围 | 验证状态 |
| --- | --- | --- |
| [SnowOrigin Studio](studio/pdf/SnowOriginStudio使用说明.pdf) · 0.1.0 | macOS `.dmg` / Windows `.exe` / Linux `.deb`；单手默认 BLE、双手默认 Wi-Fi，支持 5 种链路、录制、配网与固件升级 | 三平台安装包与 56 项内核测试 CI 通过，实机待验 |
| [Python SDK](../sdk/python/README.md) · 0.5.0 | Python 3.10+ 预编译平台 `.whl`（Windows x64 / macOS arm64 & x86_64 / Linux x64），5 种链路 + 离线回放 + Wi-Fi PTP | 三平台 CI 全量单测通过，实机待验 |
| [C / C++ SDK](../sdk/c/README.md) · 0.5.0 | 零依赖 C99 闭源核心动态/静态库（`wrist_sdk.h`），USB / 无线回调 / Wi-Fi PTP | 三平台动静态编译与 CTest 通过，实机待验 |
| [ROS 2 Jazzy](../ros2/README.md) · Ubuntu 24.04 | 五个话题、五种连接、双 Wi-Fi / 双 USB 与 Wi-Fi PTP | 离线 CI 端到端通过，实机吞吐待验 |
| Wi-Fi IEEE 1588 PTPv2 对时 | Studio、C / Python SDK 与 ROS 2 统一支持 `0x43`（`ptp`）/ `0x44`（`ptp_holdover`） | 离线状态机与回环单测通过，实机待验 |
| [双手同步采集](sop/dual-recording.md) | 双普通 Wi-Fi UDP（推荐）或双 USB 直连（不可混用），按左右手或 A/B 录制 | 双 IP 回环已测，双设备实机待验 |
| [固件升级](sop/firmware.md) · esptool | V1.68 格式 2 的 `.sofw`，支持 NeuralBand 与接收器 USB 烧录及手环无线升级 | 已离线模拟写入与回读，实机待验 |

V1.68 是产品硬件版本。SDK、SnowOrigin Studio、设备固件、接收器固件各自编号。日常肌电采集优先推荐使用蓝牙 BLE 或 Wi-Fi 无线连接；如需有线采集，请联系北京雪梦未来有限公司购买专用定制数据线。

本版未声明实测采样率、同步精度、续航、电极丝印映射或具体固件的兼容保证。真机验收请按[实机验收清单](sop/hw-acceptance.md)逐项记录。
