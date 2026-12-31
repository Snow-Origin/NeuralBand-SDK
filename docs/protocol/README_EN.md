# NeuralBand V1.68 Access & Protocol Overview

[简体中文](README.md) · **English**

[Home](../../README_EN.md) · [Timing and data](data-model_EN.md) · [Electrodes and units](electrodes_EN.md) · [Test vectors](../../samples/README_EN.md)

![Five acquisition paths](../assets/en/paths.svg)

For integration details, refer to the official **[NeuralBand Access & Communication Protocol (PDF, Chinese)](pdf/NeuralBand通讯协议.pdf)** and consume decoded standard data through the **Python SDK**, **C / C++ SDK**, **ROS 2**, or **SnowOrigin Studio**.

## Transports & Interfaces

| Transport | Recommended Use | Supported Interfaces |
| --- | --- | --- |
| **BLE (Recommended)** | Single-band mobile capture and quick setup | SnowOrigin Studio · Python · ROS 2 · C (callback integration) |
| **Standard Wi-Fi (Recommended)** | High-rate single-band, **dual-band sync**, and **IEEE 1588 PTPv2** | SnowOrigin Studio · Python · ROS 2 · C (UDP callback integration) |
| **Direct USB** | Firmware updates, provisioning, or capture with a custom cable | SnowOrigin Studio · Python · ROS 2 · C (Linux reference) |
| **BLE / ESP-NOW Dongles** | Dedicated wireless dongle environments | SnowOrigin Studio · Python · ROS 2 · C (USB frame parsing) |

> Standard USB cables may introduce power-line interference during EMG capture. Wireless BLE or Wi-Fi is recommended for routine capture; contact **Snow Origin** for a dedicated custom cable when wired capture is needed.

- **Data model & units**: [Data and time](data-model_EN.md) · [Electrodes and units](electrodes_EN.md)
- **Offline verification**: [Sample files](../../samples/README_EN.md) (run `python samples/check_protocol.py` without hardware)
- **Wi-Fi PTP reference**: See [tools/ptp/ptp4l-neuralband.conf](../../tools/ptp/ptp4l-neuralband.conf) and [08_wifi_ptp.py](../../examples/python/08_wifi_ptp.py)
