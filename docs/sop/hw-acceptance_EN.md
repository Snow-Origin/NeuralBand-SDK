# Hardware & Wi-Fi PTP Acceptance Checklist

[简体中文](hw-acceptance.md) · **English**

[Home](../../README_EN.md) · [Device Guide (PDF, Chinese)](../device/pdf/NeuralBand设备使用说明.pdf) · [Studio Guide (PDF, Chinese)](../studio/pdf/SnowOriginStudio使用说明.pdf) · [Protocol (PDF, Chinese)](../protocol/pdf/NeuralBand通讯协议.pdf)

Use this checklist to validate SnowOrigin Studio installers and SDK / ROS 2 Wi-Fi PTP alignment on physical NeuralBand V1.68 hardware before a public release.

---

## 1. SnowOrigin Studio Cross-Platform Installer Verification

Install the release packages on macOS (`.dmg`), Windows (`.exe`), and Ubuntu 22.04+ (`.deb`) and verify:

- [ ] **Launch & permissions**: Launches without manual Python setup; macOS Bluetooth/local network prompts work as documented.
- [ ] **Wireless default & custom USB cable notice**:
  - Single-band defaults to BLE; dual-band defaults to Wi-Fi.
  - Selecting USB wired displays the power-line interference and custom cable notice in the sidebar.
- [ ] **Live acquisition & 3D views**: Stable EMG (16 ch, 2000 Hz) and IMU (9-axis, 200 Hz) rates over BLE and Wi-Fi; 3D electrode highlight and 3D pose respond smoothly.
- [ ] **Single & dual recording**: Summary dialog shows written rows and quality checks; exported directory includes `emg_*.csv`, `emg_*.imu.csv`, `emg_*.channels.json`, and `emg_*.quality.json`.
- [ ] **Device hub**: 2.4 GHz Wi-Fi provisioning and firmware package import/update screens operate cleanly.

---

## 2. Wi-Fi IEEE 1588 PTPv2 Cross-Device Alignment Verification

### 1. Start the single LAN PTP Grandmaster (Linux host)

Verify the router passes IPv4 multicast `224.0.1.129` (UDP 319 / 320) and that **only one** PTP Grandmaster runs on the LAN:

```shell
sudo apt-get install -y linuxptp
sudo ptp4l -f tools/ptp/ptp4l-neuralband.conf -i <NIC e.g. eth0> -m
```

- If the capture PC or external sensors (cameras, LiDAR, mocap host) run on another machine, synchronize that machine to the same PTP Grandmaster (`ptp4l` + `phc2sys` on Linux) rather than mixing an unaligned local wall clock with PTP UTC.

### 2. Python SDK automated check

Switch the band to standard Wi-Fi mode (fast white blink) on the same 2.4 GHz LAN and run:

```shell
python examples/python/08_wifi_ptp.py --seconds 20 --out recordings/ptp_check --require-ptp
```

Verify stdout and `recordings/ptp_check/ptp_report.json`:

- [ ] `ptp_locked` is `true`, and `sync_source_counts` shows steady `ptp` samples without falling back to `legacy`.
- [ ] `rtt_us_max` stays ≤ 40000 µs under normal Wi-Fi conditions (≤ 12000 µs at lock).
- [ ] When the host shares the same UTC reference, `host_utc_delta_ms_median` stays within normal transport latency (no multi-second offset or jumps).
- [ ] `host_time_us` in `emg.csv` / `imu.csv` is strictly monotonic and `sync_source` records `ptp` (or `ptp_holdover` during brief jitter).

### 3. Studio & ROS 2 cross-check

- [ ] **SnowOrigin Studio**: Sidebar shows PTP lock during Wi-Fi capture, and exported CSVs record `ptp` / `ptp_holdover`.
- [ ] **ROS 2 Jazzy**: Run `ros2 run embodiedband_ros bridge --ros-args -p transport:=wifi -p address:=<MAC>` and confirm `sync_source == "ptp"` on `/xj002/single/status` and `/xj002/single/emg`, with `host_time_us` aligned to external UTC-synced sensors.
- [ ] **Dual Wi-Fi sync**: Capture left and right bands concurrently and verify independent PTP lock and overlapping UTC alignment.
