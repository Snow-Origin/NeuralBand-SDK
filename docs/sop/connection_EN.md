# Choose a connection

[简体中文](connection.md) · **English**

[Quick start](../quick-start_EN.md) · [Button](buttons-leds_EN.md) · [Protocols](../protocol/README_EN.md)

> **Wireless Recommended**: Use **BLE** or **Wi-Fi** for routine EMG capture (dual-band defaults to **Wi-Fi**). Standard USB cables may introduce power-line interference; contact **Snow Origin** for a dedicated custom cable if wired capture is required.

## Single and Dual connections

Single mode offers all five connections (SnowOrigin Studio defaults to BLE). [Dual mode](dual-recording_EN.md) accepts **two standard Wi-Fi UDP links (recommended default)** or **two direct USB links**. Both bands must use the same transport.

![Five connection paths and Python SDK coverage](../assets/en/paths.svg)

| Mode | Use it when |
| --- | --- |
| Direct BLE (Single default) | Fast blue blink; connect directly via the computer's Bluetooth adapter. |
| Wi-Fi UDP (Dual default) | Fast white blink; band and computer share a 2.4 GHz LAN, supporting IEEE 1588 PTPv2 time sync. |
| Direct USB wired | Fast yellow blink; firmware flashing, provisioning, or capture with a dedicated custom cable. |
| USB BLE gateway | A USB receiver connects to the band over BLE. |
| Wi-Fi private | A matching ESP-NOW receiver and firmware are installed (outside the ordinary double-click cycle). |

[Python](../../sdk/python/README_EN.md) and [ROS 2](../../ros2/README_EN.md) expose the same five transports. Disconnect SnowOrigin Studio before running SDK or ROS 2 scripts on the same band or port.
