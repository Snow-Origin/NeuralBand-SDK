# NeuralBand 使用与开发文档

[首页](../README.md) · **简体中文** · [English](README_EN.md)　｜　[SDK 总览](../sdk/README.md) · [兼容范围](compatibility.md) · [故障排查](sop/troubleshooting.md)

第一次使用？有设备可先看 **[NeuralBand 设备使用说明（PDF）](device/pdf/NeuralBand设备使用说明.pdf)** 与 **[SnowOrigin Studio 使用说明（PDF）](studio/pdf/SnowOriginStudio使用说明.pdf)**，没有设备可[用 Python 回放合成样本](../README.md#2-python-sdk)。

## 连接与录制

| 我想做什么 | 指南 |
| --- | --- |
| 戴好设备，确认方向与灯色 | [NeuralBand 设备使用说明（PDF）](device/pdf/NeuralBand设备使用说明.pdf) · [佩戴和信号检查](sop/wearing.md) · [按键与灯显](sop/buttons-leds.md) · [充电与关机](sop/charging.md) |
| 选用蓝牙、Wi-Fi、有线或接收器 | [五种连接方式](sop/connection.md) · [快速上手](quick-start.md) · [兼容范围](compatibility.md) |
| 用桌面端查看波形并录制 | [SnowOrigin Studio 使用说明（PDF）](studio/pdf/SnowOriginStudio使用说明.pdf) · [录制与导出](sop/recording.md) |
| 同时录制两台设备 | [双手录制指南](sop/dual-recording.md) · [ROS 2 双手启动](../ros2/README.md#同机双设备) |
| 实机联调与 Wi-Fi PTP 验收 | [实机验收清单](sop/hw-acceptance.md) · [Wi-Fi PTP 示例](../examples/python/08_wifi_ptp.py) |

日常肌电采集优先推荐蓝牙 BLE 或 Wi-Fi 无线连接（双手默认 Wi-Fi；普通 USB 线易引入工频干扰，如需有线采集请联系北京雪梦未来有限公司购买专用定制数据线）。

## 开发与示例

| 接入方式 | 从哪里开始 | 下一步 |
| --- | --- | --- |
| Python | [安装与自检](../sdk/python/README.md#安装与自检) · [接口速查](../sdk/python/README.md#接口速查) | [离线体验](../examples/python/README.md#无设备体验) · [单设备](../examples/python/README.md#单设备采集) · [无线与 PTP](../examples/python/README.md#无线示例) · [双设备](../examples/python/README.md#双设备采集) |
| C / C++ | [C SDK 接入指南](../sdk/c/README.md) | [公开 ABI 头文件](../sdk/c/include/wrist_sdk.h) · [Linux 采集示例](../sdk/c/examples/linux_capture.c) |
| ROS 2 Jazzy | [构建、回放与录包](../ros2/README.md) | [无线启动](../ros2/README.md#无线启动) · [肌电消息定义](../ros2/embodiedband_ros/msg/EmgBlock.msg) |

## 数据与协议

- **读 CSV。** SnowOrigin Studio 普通录制的肌电单位是 µV，Python SDK 保存整数码值。[字段和质量报告](data-files.md) · [电极对照与标称换算](protocol/electrodes.md)
- **对齐时间。** 同一设备的 EMG 和 IMU 按采样时间关联，跨设备可使用通用对时或普通 Wi-Fi IEEE 1588 PTPv2。[对齐示例](protocol/data-model.md) · [样本与预期结果](../samples/README.md)
- **接入协议。** [NeuralBand 接入与通讯协议（PDF）](protocol/pdf/NeuralBand通讯协议.pdf) · [协议总览](protocol/README.md)

## 维护与反馈

- [下载与校验](release.md) · [更新记录](../CHANGELOG.md) · [固件升级](sop/firmware.md)。日常采集无需烧录，固件包单独获取。
- [按现象排查](sop/troubleshooting.md)后仍有问题，可以[提交 Issue](https://github.com/Snow-Origin/NeuralBand-SDK/issues/new)。请隐去设备标识、配网信息和个人采集数据。
