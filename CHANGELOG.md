# 更新记录

**简体中文** · [English](CHANGELOG_EN.md)

## 0.5.0 · 闭源核心、SnowOrigin Studio 与全端 Wi-Fi PTP

- **闭源 C99 核心与多平台 wheel**：收口 `wrist_sdk.h` 不透明句柄 ABI（严格导出 34 个公开符号），Python 改造为轻量 `ctypes` 薄壳并自动产出 Windows x64 / macOS（arm64 & x86_64）/ Linux x64 预编译平台 `.whl`；对外发布包自动过滤内部源码并做完整性与防泄漏校验。
- **SnowOrigin Studio 替代旧版 Viewer**：移除旧版 PySide6/QML Viewer，统一使用跨平台桌面端 SnowOrigin Studio（`.dmg` / `.exe` / `.deb`），单手默认蓝牙 BLE、双手默认 Wi-Fi，并增加普通 USB 线工频干扰与定制数据线提示。
- **全端普通 Wi-Fi IEEE 1588 PTPv2 对时**：C 核心、Python SDK、ROS 2 Jazzy 与 SnowOrigin Studio 统一支持 Wi-Fi PTP（`0x43` / `0x44` 守时与 `sync_source` 标记），配套提供 [08_wifi_ptp.py](examples/python/08_wifi_ptp.py)、[ptp4l-neuralband.conf](tools/ptp/ptp4l-neuralband.conf) 与[实机验收清单](docs/sop/hw-acceptance.md)。
- **三本品牌官方 PDF 手册**：拆分并发布带公司 Logo 的《NeuralBand 设备使用说明》、《SnowOrigin Studio 使用说明》与《NeuralBand 接入与通讯协议》，下线暴露底层编解码细节的旧版 Markdown 文档。

## 0.4.8 · 双手 Viewer

- [双手模式](docs/sop/dual-recording.md)支持双 USB 直连和同一电脑上的双普通 Wi-Fi UDP。两侧各显示 16 通道肌电，分别统计接收速率、样本数和缺失率。单手保留五种连接，默认 USB。
- 显示和录制范围可以分开选择。按回读手别保存，手别重复或不明时按设备 A、B 保存。Wi-Fi 波形显示和 CSV 录制分别处理迟到的补传数据。
- 更新中英文入口、截图和[录制指南](docs/sop/dual-recording.md)。用户版烧录支持在兼容设备上通过 USB 直接核验 U8。双设备实机、同步精度与烧录待验。

## 0.4.7 · 同机双设备

- [Python 双设备录制](docs/sop/dual-recording.md) 和 [ROS 2 双手启动](ros2/README.md) 支持同一台电脑接两台普通 Wi-Fi 设备。默认仍为双 USB。
- 两路共用 UDP 监听端口，按地址和回报手别核对身份，分别处理时钟、缺口和文件。双设备只接受同类 USB 或普通 Wi-Fi 连接。单设备保留五种入口。

## 0.4.6 · 无线采集

- Python 与 ROS 2 新增 BLE、普通 Wi-Fi UDP、BLE Dongle 和 ESP-NOW Dongle，默认仍为 USB 直连。
- 新增按地址发现和核对手别、F2/F3 重组、ER/BP1 解码、缺口补发及链路状态。[连接示例](sdk/python/README.md)

## 0.4.5 · 统一 SDK 交付

- C/C++、Python 和 ROS 2 统一使用 0.4.5，通过 [SDK 总览](sdk/README.md) 分别接入。发布包内附 Python wheel 和校验清单。

- 新增 [C / C++ SDK](sdk/c/README.md)、Linux USB 示例和虚拟串口测试。Python 新增出厂 SN、完整手别码和可选 Q15 录制。默认 CSV 保持原列。

- 补充 [USB、BLE、Wi-Fi、BLE Dongle 和 ESP-NOW Dongle 协议](docs/protocol/README.md)、共用控制与合成报文。C 新增无线手别 ID 及完整码解析。

## 0.2.0a2 · ROS 2 预览

- 增加 [Jazzy 节点](ros2/README.md)、原始数据块、标准单位话题、设备状态与双设备启动文件。
- 增加[候选电极图](docs/protocol/electrodes.md)和 Python 单位换算，原有 CSV 列序不变。
- 增加发布包核验与[固件申请入口](docs/release.md)。实机验收仍待完成。

## 0.2.0a1 · 有线采集预览

- 新增英文文档和图示、Viewer 英文启动入口，以及动作示例的英文提示与图表。

- 增加设备发现、固件版本、电池电压、固件电量和手别查询。
- 增加左右设备并行录制、USB 时钟同步和会话报告，保留原始设备时间。
- 分别检查 EMG 和 IMU 的停更、序号、时间与样本率，新增肌电平直和触及量程边界提示。
- 增加动作对照、双设备和设备查询示例。新增[发布流程](docs/release.md)和[兼容矩阵](docs/compatibility.md)。
- 保留默认单设备 CSV 列。示例 03 新增 `quality.json`，完整性检查失败时保留数据并返回非零退出码。

## 0.1.0.dev0 · 开发预览

![本版 Viewer 功能示意，顶部可切换实时采集与固件烧录，采集时可查看两路计数并录制](docs/assets/viewer-guide.svg)

- 增加 NeuralBand V1.68 有线直连指南、操作速查、录制流程和连接排查。
- 提供 Python USB 接收端、合成回放、CSV 录制和断线重连示例。
- 采用 V1.68 EMGIMUViewer 采集界面，默认 USB 有线，包含肌电、九轴 IMU、频谱、SNR 和 3D 姿态页面。
- 恢复 Viewer 固件烧录页，支持导入 V1.68 的 USB 固件包，分别烧录 NeuralBand 和 Dongle。升级后请重新运行 `--install-deps`。
- 补充有线协议、数据字段以及 BLE、接收器、普通 Wi-Fi 概要。
- 为佩戴、连接、录制和排障步骤补充图示，增加协议时序、字段偏移和样例时间对齐图。

本预览未完成实机验收，详见[兼容范围](docs/compatibility.md)。
