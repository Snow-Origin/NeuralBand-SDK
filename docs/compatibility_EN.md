# Compatibility

[简体中文](compatibility.md) · **English**

[Home](../README_EN.md) · [Protocol overview](protocol/README_EN.md) · [Hardware acceptance](sop/hw-acceptance_EN.md)

![Five transports in SnowOrigin Studio, Python and ROS 2](assets/en/paths.svg)

SDK **0.5.0** follows the communication protocol of NeuralBand **V1.68** firmware **0.3.7**. This is the reference firmware. The minimum compatible build has yet to be determined. See the [matrix](compatibility.json) and [release process](release_EN.md).

| Configuration | Scope | Evidence |
| --- | --- | --- |
| [SnowOrigin Studio](studio/pdf/SnowOriginStudio使用说明.pdf) · 0.1.0 | macOS `.dmg` / Windows `.exe` / Linux `.deb`; BLE default (single), Wi-Fi default (dual), 5 transports, recording, provisioning & flashing | Cross-platform installers and 56 kernel tests pass in CI; hardware pending |
| [Python SDK](../sdk/python/README_EN.md) · 0.5.0 | Python 3.10+ prebuilt wheels (Windows x64, macOS arm64 & x86_64, Linux x64), all 5 transports, replay & Wi-Fi PTP | All unit/integration tests pass across 3 OSes in CI; hardware pending |
| [C / C++ SDK](../sdk/c/README_EN.md) · 0.5.0 | Dependency-free C99 compiled core (`wrist_sdk.h`), USB, wireless callbacks & Wi-Fi PTP | Shared/static builds and CTest pass on 3 OSes; hardware pending |
| [ROS 2 Jazzy](../ros2/README_EN.md) · Ubuntu 24.04 | Five topics, five transports, dual Wi-Fi / dual USB & Wi-Fi PTP | End-to-end offline CI passed; live throughput pending |
| Wi-Fi IEEE 1588 PTPv2 | Unified `0x43` (`ptp`) / `0x44` (`ptp_holdover`) support across Studio, C / Python SDK, and ROS 2 | Offline state machine & loopback tests passed; live master pending |
| [Dual-band capture](sop/dual-recording_EN.md) | Dual Wi-Fi UDP (recommended) or dual USB (no mixed pairs), left/right or A/B recording | Two-IP loopback tested; dual hardware pending |
| [Firmware updates](sop/firmware_EN.md) · esptool | V1.68 format 2 `.sofw` for band & dongle USB flashing plus wireless band updates | Offline simulated write/readback verified; hardware pending |

Hardware, SnowOrigin Studio, SDK, and firmware are versioned independently. Wireless BLE or Wi-Fi is recommended for routine EMG capture; contact Snow Origin for a dedicated custom cable when wired USB capture is required.

This release makes no hardware claims about measured sample rate, clock accuracy, battery life, or electrode mapping. Follow the [hardware acceptance checklist](sop/hw-acceptance_EN.md) when qualifying hardware combinations.
