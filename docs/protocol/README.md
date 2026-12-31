# NeuralBand V1.68 接入与通讯协议

**简体中文** · [English](README_EN.md)

[首页](../../README.md) · [时间与数据](data-model.md) · [电极与单位](electrodes.md) · [测试向量](../../samples/README.md)

![五种采集入口](../assets/paths.svg)

外部集成与二次开发请优先查阅官方 PDF 手册：**[NeuralBand 接入与通讯协议（PDF）](pdf/NeuralBand通讯协议.pdf)**，并直接通过 **Python SDK / C SDK / ROS 2** 或 **SnowOrigin Studio** 获取解码后的标准数据。

## 连接方式与接入入口

| 连接方式 | 推荐场景 | 支持入口 |
| --- | --- | --- |
| **蓝牙 BLE（推荐）** | 单手移动采集、日常快速连接 | SnowOrigin Studio · Python · ROS 2 · C（回调接入） |
| **普通 Wi-Fi（推荐）** | 单手高带宽采集、**双手同步采集**、**IEEE 1588 PTPv2 对时** | SnowOrigin Studio · Python · ROS 2 · C（UDP 回调接入） |
| **USB 有线直连** | 固件升级、初次配网、使用专用定制数据线采集 | SnowOrigin Studio · Python · ROS 2 · C（Linux 参考） |
| **BLE / ESP-NOW 接收器** | 多机抗干扰或指定私有协议环境 | SnowOrigin Studio · Python · ROS 2 · C（USB 帧解析） |

> 普通 USB 数据线采集易引入工频干扰，日常肌电采集优先推荐使用蓝牙 BLE 或 Wi-Fi；如需有线采集，请联系**北京雪梦未来有限公司**购买专用定制数据线。

- **数据模型与单位**：[数据与时间定义](data-model.md) · [电极对照与单位换算](electrodes.md)
- **离线自检样本**：[测试样本说明](../../samples/README.md)（运行 `python samples/check_protocol.py` 离线核对，无需连接设备）
- **Wi-Fi PTP 主钟配置**：见 [tools/ptp/ptp4l-neuralband.conf](../../tools/ptp/ptp4l-neuralband.conf) 与 [08_wifi_ptp.py](../../examples/python/08_wifi_ptp.py)
