# 实机联调与 Wi-Fi PTP 验收清单

**简体中文** · [English](hw-acceptance_EN.md)

[首页](../../README.md) · [设备说明（PDF）](../device/pdf/NeuralBand设备使用说明.pdf) · [Studio 说明（PDF）](../studio/pdf/SnowOriginStudio使用说明.pdf) · [通讯协议（PDF）](../protocol/pdf/NeuralBand通讯协议.pdf)

本清单用于在正式发布或交付客户前，结合实体 NeuralBand V1.68 完成桌面软件与 SDK / ROS 2 的真机验证。

---

## 一、三平台 SnowOrigin Studio 安装包验收

分别在 macOS（`.dmg`）、Windows（`.exe`）、Ubuntu 22.04+（`.deb`）上安装构建产物并逐项核对：

- [ ] **首次启动与权限**：无需手动安装 Python；macOS 蓝牙/本地网络权限弹窗正常，Linux 串口 `dialout` 权限说明准确。
- [ ] **无线优先与 USB 定制线提示**：
  - 单手默认选中「蓝牙 BLE」，双手默认选中「Wi-Fi」。
  - 切换至「USB 有线」时，左侧栏清晰展示定制数据线与工频干扰提醒。
- [ ] **实时采集与 3D 视图**：蓝牙 BLE 与普通 Wi-Fi 下，EMG 16 路（2000 Hz）与 IMU 9 轴（200 Hz）接收率稳定，3D 电极图与三维姿态联动正常。
- [ ] **单/双手录制导出**：起录、停录结果弹窗展示写入行数与完整性检查，导出目录包含 `emg_*.csv`、`emg_*.imu.csv`、`emg_*.channels.json`、`emg_*.quality.json`。
- [ ] **设备管理**：Wi-Fi 2.4 GHz 配网、固件导入与升级页交互正常。

---

## 二、Wi-Fi IEEE 1588 PTPv2 跨设备时间对齐验收

### 1. 准备局域网唯一 PTP 主钟（Linux 主机）

确保局域网路由器放行 IPv4 组播 `224.0.1.129`（UDP 319 / 320），且网内**仅运行一台** PTP 主钟：

```shell
sudo apt-get install -y linuxptp
sudo ptp4l -f tools/ptp/ptp4l-neuralband.conf -i <网卡名如 eth0> -m
```

- 若采集电脑或外部传感器（工业相机、雷达、动捕主机）是另一台主机，请将其同步至同一 PTP 主钟（Linux 侧运行 `ptp4l` + `phc2sys`），切勿直接混用未对齐的本地墙钟。

### 2. Python SDK 一键实机验收

将手环切换至普通 Wi-Fi 模式（白灯快闪）并连入同一 2.4 GHz 局域网，运行：

```shell
python examples/python/08_wifi_ptp.py --seconds 20 --out recordings/ptp_check --require-ptp
```

核对输出与 `recordings/ptp_check/ptp_report.json`：

- [ ] `ptp_locked` 为 `true`，`sync_source_counts` 中 `ptp` 占比稳定，无大量退回 `legacy` 或 `unaligned`。
- [ ] `rtt_us_max` 正常环境下 ≤ 40000 µs（建锁时 ≤ 12000 µs）。
- [ ] 若本机与 PTP 主钟同步，`host_utc_delta_ms_median` 稳定在几毫秒到十几毫秒的传输延迟范围内（无秒级或随机跳变）。
- [ ] `emg.csv` / `imu.csv` 的 `host_time_us` 单调递增、`sync_source` 列为 `ptp`（短时抖动期为 `ptp_holdover`）。

### 3. Studio 与 ROS 2 交叉验收

- [ ] **SnowOrigin Studio**：Wi-Fi 实时采集中左侧栏「时间同步」显示已锁定 PTP，录制 CSV 中 `sync_source` 标记 `ptp` / `ptp_holdover`。
- [ ] **ROS 2 Jazzy**：运行 `ros2 run embodiedband_ros bridge --ros-args -p transport:=wifi -p address:=<MAC>`，核对 `/xj002/single/status` 与 `/xj002/single/emg` 中的 `sync_source == "ptp"`，且 `host_time_us` 与外部同源 UTC 传感器对齐。
- [ ] **双手 Wi-Fi 同步**：同时连接左右两台手环，验证两路独立完成 PTP 对时且 `host_time_us` 重叠区间偏差满足业务要求。
