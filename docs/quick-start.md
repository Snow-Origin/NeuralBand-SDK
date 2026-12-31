# 第一次快速上手采集

**简体中文** · [English](quick-start_EN.md)

[首页](../README.md) · [全部文档](README.md) · [按键灯显速查](sop/buttons-leds.md) · [遇到问题](sop/troubleshooting.md)

准备 NeuralBand V1.68 与电脑（日常肌电采集优先推荐蓝牙 BLE 或 Wi-Fi；如需 USB 有线采集，请联系北京雪梦未来有限公司购买专用定制数据线）。默认流程不需要接收器、蓝牙配对或 Wi-Fi 配网。

以下步骤使用「实时采集」中的「单手」。同时连接两台设备时，请参阅[双手录制指南](sop/dual-recording.md)。

## 1. 打开 SnowOrigin Studio

1. 安装对应系统的 **SnowOrigin Studio** 桌面安装包（macOS `.dmg`、Windows `.exe` 或 Linux `.deb`），或按 `apps/studio/` 说明从源码构建。
2. 安装后直接打开 **SnowOrigin Studio**，应用内置运行内核，无需手动配置 Python。

完整界面说明和系统权限要求见 [SnowOrigin Studio 使用说明（PDF）](studio/pdf/SnowOriginStudio使用说明.pdf)。日常采集无需烧录。

## 2. 插线并开机

![设备通过 Type-C 数据线直连电脑，长按约 1 秒松手开机，黄灯快闪表示有线等待连接](assets/usb-start.svg)

1. 按[佩戴指南](sop/wearing.md)核对左右手和电极方向。
2. 将设备直接接入电脑。关机插线可能只进入充电待机，长按约 1 秒后松手开机。
3. 有线模式等待连接时黄灯快闪。若看到蓝灯或白灯快闪，参照[模式切换](sop/connection.md)。已经连接时请先关闭占用端口的其他程序。

## 3. 看到两路数据

![SnowOrigin Studio 控件示意，选择 USB 有线，扫描并连接设备，观察两路计数，再开始录制](assets/viewer-guide.svg)

*图中合并展示了两个波形页的位置。实际界面可分别查看[肌电波形](assets/viewer.png)和[九轴 IMU](assets/viewer-imu.png)。*

在左侧「当前设备」中将默认蓝牙切换为「USB 有线」，点击「扫描」。核对设备列表里的设备，选中后点击「连接」。如使用的是 USB 接收器，请先按[连接方式](sop/connection.md)选择对应入口。

在左侧「采集状态」确认两路均有接收率，点状态条可查看详细计数。先静止，再轻握、放松，查看「肌电波形」。切换到「IMU」并转动手腕，观察三轴加速度、角速度和磁场的变化。

## 4. 保存第一份数据

![先检查两路数据，开始录制约 10 秒后停止，等写入完成再从设置打开目录](assets/recording.svg)

点击「开始录制」，约 10 秒后点击「停止录制」。等待写入完成，从结果页打开录制目录，检查同一时间戳对应的 `emg_*.csv` 和 `emg_*.imu.csv`，再点击「断开连接」。[录制与检查](sop/recording.md)
