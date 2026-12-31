<div align="center">
  <picture>
    <source media="(prefers-color-scheme: dark)" srcset="docs/assets/snoworigin-logo-dark.png">
    <source media="(prefers-color-scheme: light)" srcset="docs/assets/snoworigin-logo.png">
    <img alt="SnowOrigin" src="docs/assets/snoworigin-logo.png" width="68" height="68">
  </picture>

  <h1>NeuralBand SDK &amp; SnowOrigin Studio</h1>

  [简体中文](README.md) · **English**

  [![SDK](https://img.shields.io/badge/SDK-0.5.0-006E72)](CHANGELOG_EN.md)
  [![Platform](https://img.shields.io/badge/Platform-macOS%20%7C%20Windows%20%7C%20Linux-202B31)](docs/compatibility_EN.md)
  [![Bindings](https://img.shields.io/badge/API-Python%203.10%2B%20%7C%20C99%20%7C%20ROS%202%20Jazzy-075F9C)](sdk/README_EN.md)
  [![Public SDK verification](https://github.com/Snow-Origin/NeuralBand-SDK/actions/workflows/verify.yml/badge.svg)](https://github.com/Snow-Origin/NeuralBand-SDK/actions/workflows/verify.yml)

  Cross-platform desktop capture software and multi-language SDK for **NeuralBand (16-channel surface EMG + 9-axis IMU)**, supporting live waveform visualization, synchronized recording, application integration, and robotics workflows.
</div>

---

## Key Features

- **Ready-to-Use Desktop App (SnowOrigin Studio)**: Native installers for macOS (`.dmg`), Windows (`.exe`), and Linux (`.deb`) with zero manual Python setup. Includes single/dual-band live views (EMG, RMS envelope, spectrum, SNR, IMU, 3D pose), CSV recording, Wi-Fi provisioning, and firmware updates.
- **Compiled C99 Core + Multi-Language Bindings**: Unified shared-library core exposing **Python platform wheels (`.whl`)**, **C / C++ (`wrist_sdk.h`)**, and **ROS 2 Jazzy**, delivering decoded standard data directly to user applications.
- **Five Transports & Dual-Band Sync**: Single-band capture over BLE, standard Wi-Fi (UDP), direct USB, BLE Dongle, or ESP-NOW Dongle; dual-band capture over dual Wi-Fi or dual USB.
- **Time Synchronization**: Supports four-timestamp host clock alignment across all links, plus standard **IEEE 1588 PTPv2** over Wi-Fi (UDP 319 / 320 ranging with UDP 3340 UTC mapping reports).

> [!NOTE]
> **Recommended Connection**: Wireless **BLE** or **Wi-Fi** is recommended for EMG capture (dual-band mode defaults to **Wi-Fi**). Standard USB cables may introduce power-line interference during EMG acquisition; if wired capture is required, please contact **Snow Origin** for a dedicated custom cable.

![NeuralBand left/right orientation and shell color guide](docs/device/pdf/assets/00-wearing-guide.png)

---

## Quick Start

### 1. Desktop App (SnowOrigin Studio)

Install from the native package for your OS (macOS `.dmg`, Windows `.exe`, or Linux `.deb`) and launch directly. See the **[SnowOrigin Studio User Guide (PDF, Chinese)](docs/studio/pdf/SnowOriginStudio使用说明.pdf)** for step-by-step visuals.

<details>
<summary>Preview SnowOrigin Studio single-band, dual-band, and IMU views</summary>

![SnowOrigin Studio single-band 16-channel EMG and 3D electrode map](docs/assets/en/viewer.png)

![SnowOrigin Studio dual-band Wi-Fi EMG capture](docs/assets/en/viewer-dual.png)

[See nine-axis IMU view](docs/assets/en/viewer-imu.png) · [See firmware update view](docs/assets/en/viewer-flash.png)

</details>

### 2. Python SDK

**Install the platform `.whl` from a release bundle** (Windows x64, macOS arm64 / x86_64, Linux x64; Python 3.10+):

```shell
python -m pip install --find-links ./sdk/python/dist embodiedband
python examples/python/01_replay.py
```

**Minimal example** (offline replay & live wireless recording):

```python
from embodiedband import Band, Recorder, discover, v168

# Offline replay check (no hardware required)
with Band.replay("samples/session-01.hex") as band:
    for block in band.stream():
        if block.kind == "emg":
            uv = [v168.emg_uv(c) for c in block.values[0]]

# Live Wi-Fi capture and 10-second CSV recording (ble / wifi / usb / ble_dongle / esp_now)
devices = discover(transport="wifi", timeout=4)
with Band.connect(transport="wifi", address=devices[0].address) as band:
    with Recorder("recordings/run01", sync=True, pose=True) as rec:
        for block in band.stream(seconds=10, sync=True):
            rec.write(block)
```


### 3. C / C++ SDK

Dependency-free C99 shared/static library with an opaque-handle ABI ([sdk/c/include/wrist_sdk.h](sdk/c/include/wrist_sdk.h)):

```shell
cmake -S sdk/c -B build/c -DCMAKE_BUILD_TYPE=Release
cmake --build build/c --config Release
./build/c/wrist_replay samples/session-01.hex
```

### 4. ROS 2 Jazzy

On Ubuntu 24.04 (ROS 2 Jazzy), install the Linux wheel, then build and launch the bridge publishing `emg`, `imu_raw`, `imu`, `magnetic_field`, and `status`:

```shell
colcon build --base-paths ros2
source install/setup.bash
ros2 launch embodiedband_ros dual.launch.py --show-args
```

---

## Platform & Capability Matrix

| Interface | Operating Systems | Transports | Dual-Band | Highlights |
| --- | --- | --- | --- | --- |
| **SnowOrigin Studio** | macOS / Windows / Linux | BLE (default), Wi-Fi, USB, 2 Dongles | Dual Wi-Fi (default) / Dual USB | EMG, RMS envelope, spectrum, SNR, 3D pose, CSV recording, provisioning & flashing |
| **Python SDK** | macOS / Windows / Linux (x64 & Apple Silicon) | All 5 transports + offline replay | Dual Wi-Fi / Dual USB | Discovery, streaming, time sync, quality checks, CSV recording |
| **C / C++ SDK** | macOS / Windows / Linux | USB (Linux ref) + wireless callbacks | Multi-session handles | Zero-dependency C99 core, Pull/Drain batch API, unit conversion |
| **ROS 2 Jazzy** | Ubuntu 24.04 | All 5 transports + replay | Dual Wi-Fi / Dual USB | Five standard/raw topics, `rosbag2` record/replay, dual launch |

> Reference hardware: NeuralBand V1.68 · Reference firmware: 0.3.7 · SDK: 0.5.0. See [compatibility](docs/compatibility_EN.md) for validation status.

---

## Repository Structure

```text
EmbodiedBand-SDK/
├── apps/studio/        # SnowOrigin Studio desktop app (Tauri v2 + React + Sidecar)
├── sdk/c/              # C99 core library, public ABI header (wrist_sdk.h), and CTest
├── sdk/python/         # Python ctypes thin wrapper, platform wheel builder, and unit tests
├── ros2/               # ROS 2 Jazzy package (embodiedband_ros) and tests
├── examples/python/    # Progressive examples 01–07 (replay, stream, record, dual, motion)
├── samples/            # Offline replay stream and CSV samples (emg.csv / imu.csv)
├── docs/               # Official PDF guides, SOPs, protocol docs, and compatibility matrix
└── tools/              # Release bundle packaging and integrity verification scripts
```

---

## Documentation

**Official PDF Manuals**
- **[NeuralBand Device User Guide (PDF, Chinese)](docs/device/pdf/NeuralBand设备使用说明.pdf)** — Sensor/interface specs, wearing guide, button & LED reference, wireless advice, and charging/power
- **[SnowOrigin Studio User Guide (PDF, Chinese)](docs/studio/pdf/SnowOriginStudio使用说明.pdf)** — Desktop installation, connection, live views, CSV recording, and device management
- **[NeuralBand Access & Communication Protocol (PDF, Chinese)](docs/protocol/pdf/NeuralBand通讯协议.pdf)** — Network/port requirements, decoded data model, units, Wi-Fi PTP sync, and SDK overview

| Category | Links |
| --- | --- |
| **Getting Started & SOPs** | [Documentation Index](docs/README_EN.md) · [Quick Start](docs/quick-start_EN.md) · [Five Connections](docs/sop/connection_EN.md) · [Dual Recording](docs/sop/dual-recording_EN.md) · [Troubleshooting](docs/sop/troubleshooting_EN.md) |
| **SDK & Data** | [SDK Overview](sdk/README_EN.md) · [Python SDK](sdk/python/README_EN.md) · [C / C++ SDK](sdk/c/README_EN.md) · [ROS 2](ros2/README_EN.md) · [Python Examples](examples/python/README_EN.md) · [CSV Fields & Units](docs/data-files_EN.md) |
| **Releases** | [Compatibility](docs/compatibility_EN.md) · [Downloads & Verification](docs/release_EN.md) · [Changelog](CHANGELOG_EN.md) |
