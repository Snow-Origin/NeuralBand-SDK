# Your first USB recording

[简体中文](quick-start.md) · **English**

[Home](../README_EN.md) · [Documentation](README_EN.md) · [Button and LED reference](sop/buttons-leds_EN.md) · [Troubleshooting](sop/troubleshooting_EN.md)

Use a NeuralBand V1.68, a USB-C **data** cable and a Mac or Windows PC. Direct USB needs no receiver, pairing or Wi-Fi.

For two bands, see [Dual recording](sop/dual-recording_EN.md). This walkthrough uses **Single**.

## 1. Launch SnowOrigin Studio

1. Install the **SnowOrigin Studio** desktop package for your platform (macOS `.dmg`, Windows `.exe`, or Linux `.deb`), or build from `apps/studio/`.
2. Open **SnowOrigin Studio** directly. The desktop app bundles its own runtime kernel and requires no manual Python setup.

See the [SnowOrigin Studio user guide (PDF)](studio/pdf/SnowOriginStudio使用说明.pdf) for full instructions and permissions. Routine capture requires no firmware update.

## 2. Connect and power on

![Connect the band directly to the computer and hold the button for about one second](assets/en/usb-start.svg)

1. Check [fit, side and orientation](sop/wearing_EN.md).
2. Connect the band directly. A powered-off band may start charging only. Hold the button for about one second and release.
3. Look for a fast yellow flash. For blue or white, see [switching modes](sop/connection_EN.md). Close any other program using the port.

## 3. Check both streams

![Select USB wired, scan, connect, check both counters and record](assets/en/viewer-guide.svg)

The diagram shows both views together. The SnowOrigin Studio has separate [EMG](assets/en/viewer.png) and [IMU](assets/en/viewer-imu.png) tabs.

Under **Current device**, change the default Bluetooth LE transport to **USB wired**, click **Scan**, select the band, then click **Connect**. For a receiver, choose the matching [connection](sop/connection_EN.md).

Check both input rates under **Stream status**. Click the status strip for detailed counters. Rest, grip gently, then relax while watching **EMG**. Select **IMU** and turn your wrist to check acceleration, angular velocity and magnetic field.

## 4. Save a short recording

![Record for ten seconds, stop, then open the folder in Settings](assets/en/recording.svg)

Click **Record**. After about ten seconds, click **Stop recording** and wait for writing to finish. Open the recording folder from the results. Check for `emg_*.csv` and `emg_*.imu.csv` with the same prefix, then click **Disconnect**. [Check the files](sop/recording_EN.md).
