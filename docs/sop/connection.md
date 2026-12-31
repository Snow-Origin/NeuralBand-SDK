# 选择连接方式

**简体中文** · [English](connection_EN.md)

[快速开始](../quick-start.md) · [按键速查](buttons-leds.md) · [协议总览](../protocol/README.md)

> **无线优先**：日常肌电采集优先推荐使用**蓝牙 BLE** 或 **Wi-Fi**（双手采集默认 **Wi-Fi**）。普通 USB 数据线采集易引入工频干扰，如需使用 USB 有线采集，请联系**北京雪梦未来有限公司**购买专用定制数据线。

## 单手与双手连接

单手模式提供五种连接（SnowOrigin Studio 默认蓝牙 BLE）。[双手模式](dual-recording.md)支持两台设备都用**普通 Wi-Fi UDP（默认推荐）**，或都用 **USB 直连**，不可混用连接方式。

![五种连接路径对照，USB 蓝牙网关和 Wi-Fi 私有协议需要接收器](../assets/paths.svg)

以下方式可在 SnowOrigin Studio 左侧栏选择（[Python](../../sdk/python/README.md) 和 [ROS 2](../../ros2/README.md) 通过 `transport` 参数选择同样的五种连接）：

| 接法 | 如何区分 |
| --- | --- |
| 蓝牙 BLE（单手推荐） | 蓝灯快闪，通过电脑蓝牙直连，按设备地址区分同名设备 |
| 普通 Wi-Fi UDP（双手推荐） | 白灯快闪，设备与电脑接入同一 2.4 GHz 局域网，支持 IEEE 1588 PTPv2 时间同步 |
| USB 有线直连 | 黄灯快闪，用于固件烧录、初次配网或配合专用定制数据线采集 |
| USB 蓝牙网关 | 电脑接入接收器，再由接收器连接 BLE 设备 |
| Wi-Fi 私有协议 | 使用匹配的 ESP-NOW 接收器，不在普通双击循环中 |

## 切换模式与端口独占

等待连接时按灯色确认当前模式（蓝牙蓝灯 / Wi-Fi 白灯 / 有线黄灯）。如需切换，先停止录制并断开连接，双击设备按键按**有线 → BLE → 普通 Wi-Fi** 循环切换，重启完成后重新扫描。同一设备或串口同时只由一个程序独占，运行 SDK / ROS 2 前请先在 SnowOrigin Studio 中断开连接。
