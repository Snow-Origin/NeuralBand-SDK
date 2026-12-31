# NeuralBand Guides & Documentation

[Home](../README_EN.md) · [简体中文](README.md) · **English**　｜　[SDK index](../sdk/README_EN.md) · [Compatibility](compatibility_EN.md) · [Troubleshooting](sop/troubleshooting_EN.md)

First time here? Start with the **[NeuralBand Device Guide (PDF, Chinese)](device/pdf/NeuralBand设备使用说明.pdf)** and **[SnowOrigin Studio Guide (PDF, Chinese)](studio/pdf/SnowOriginStudio使用说明.pdf)**, or [replay synthetic samples in Python](../README_EN.md#2-python-sdk).

## Connect and record

| Goal | Guide |
| --- | --- |
| Check fit, orientation, and LEDs | [NeuralBand Device Guide (PDF, Chinese)](device/pdf/NeuralBand设备使用说明.pdf) · [Fit and signal checks](sop/wearing_EN.md) · [Buttons and LEDs](sop/buttons-leds_EN.md) · [Charging and shutdown](sop/charging_EN.md) |
| Choose BLE, Wi-Fi, wired, or a dongle | [Five connections](sop/connection_EN.md) · [Quick start](quick-start_EN.md) · [Compatibility](compatibility_EN.md) |
| View signals and record with desktop app | [SnowOrigin Studio Guide (PDF, Chinese)](studio/pdf/SnowOriginStudio使用说明.pdf) · [Recording and export](sop/recording_EN.md) |
| Record two bands | [Dual recording guide](sop/dual-recording_EN.md) · [ROS 2 dual launch](../ros2/README_EN.md#two-bands-on-one-computer) |
| Hardware & Wi-Fi PTP acceptance | [Hardware acceptance checklist](sop/hw-acceptance_EN.md) · [Wi-Fi PTP example](../examples/python/08_wifi_ptp.py) |

Wireless BLE or Wi-Fi is recommended for routine EMG capture (dual-band defaults to Wi-Fi; standard USB cables may introduce power-line interference—contact Snow Origin for a dedicated custom cable if wired capture is required).

## Development and examples

| Integration | Start here | Next steps |
| --- | --- | --- |
| Python | [Installation](../sdk/python/README_EN.md#installation-and-self-check) · [API reference](../sdk/python/README_EN.md#api-reference) | [Offline](../examples/python/README_EN.md#without-a-band) · [Single band](../examples/python/README_EN.md#one-band) · [Wireless & PTP](../examples/python/README_EN.md#wireless-examples) · [Two bands](../examples/python/README_EN.md#two-bands) |
| C / C++ | [C SDK guide](../sdk/c/README_EN.md) | [Public ABI header](../sdk/c/include/wrist_sdk.h) · [Linux capture example](../sdk/c/examples/linux_capture.c) |
| ROS 2 Jazzy | [Build, replay and record](../ros2/README_EN.md) | [Wireless startup](../ros2/README_EN.md#wireless-startup) · [EMG message](../ros2/embodiedband_ros/msg/EmgBlock.msg) |

## Data and protocols

- **Read CSV files.** Standard SnowOrigin Studio recordings store EMG in µV. The Python SDK stores integer counts. [Fields and quality reports](data-files_EN.md) · [Electrodes and nominal conversions](protocol/electrodes_EN.md)
- **Align streams.** Match EMG and IMU by sample time; align across devices with 4-timestamp sync or Wi-Fi IEEE 1588 PTPv2. [Timing example](protocol/data-model_EN.md) · [Samples and expected output](../samples/README_EN.md)
- **Protocols.** [NeuralBand Access & Protocol (PDF, Chinese)](protocol/pdf/NeuralBand通讯协议.pdf) · [Protocol overview](protocol/README_EN.md)

## Maintenance and support

- [Downloads and verification](release_EN.md) · [Changelog](../CHANGELOG_EN.md) · [Firmware updates](sop/firmware_EN.md). Routine capture requires no update. Obtain firmware separately.
- If [troubleshooting](sop/troubleshooting_EN.md) does not solve the issue, [report it](https://github.com/Snow-Origin/NeuralBand-SDK/issues/new). Remove device identifiers, network settings and personal recordings before sharing.
