"""Wi-Fi IEEE 1588 PTPv2 capture, external-clock alignment check, and offline self-test."""
import argparse
from collections import Counter
import json
from pathlib import Path
import struct
import time

from embodiedband import Band, Recorder, _native, discover
from embodiedband.clock import Clock


def _run_self_check():
    """Verify Wi-Fi PTP 0x43 (locked) and 0x44 (holdover) mapping offline without hardware."""
    utc_offset = 1750000000000000
    ptp_pkt = struct.pack(
        "<BBBH4q", 0xDD, 1, 0x43, 1, 100000, utc_offset, 8000, 100000 + utc_offset
    )
    hold_pkt = struct.pack(
        "<BBBH4q", 0xDD, 1, 0x44, 2, 120000, utc_offset + 1, 60000, 120000 + utc_offset + 1
    )
    clk = Clock(link=_native.WRIST_LINK_WIFI)
    assert clk.handle(ptp_pkt) is None
    assert clk.sync_source == "ptp" and clk.rtt_us == 8000
    mapped = clk.map_times((101000, 101500), "emg")
    assert mapped == (101000 + utc_offset, 101500 + utc_offset), mapped
    assert clk.handle(hold_pkt) is None
    assert clk.sync_source == "ptp_holdover" and clk.rtt_us == 60000
    print(f"PTP self-check OK: ptp -> ptp_holdover, mapped_utc_us={mapped[0]}")


def _align_summary(sources, rtts, host_diffs):
    return {
        "sync_source_counts": dict(sources),
        "ptp_locked": sources.get("ptp", 0) > 0,
        "rtt_us_min": min(rtts) if rtts else None,
        "rtt_us_max": max(rtts) if rtts else None,
        "host_utc_delta_ms_median": (
            round(sorted(host_diffs)[len(host_diffs) // 2] / 1000.0, 3) if host_diffs else None
        ),
    }


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--address", help="Wristband Wi-Fi STA MAC (12 hex digits); auto-discovers if omitted")
    parser.add_argument("--seconds", type=float, default=15.0, help="Capture duration in seconds")
    parser.add_argument("--out", type=Path, help="Optional unused directory to save synced CSV + ptp_report.json")
    parser.add_argument("--require-ptp", action="store_true", help="Exit non-zero if no ptp-aligned samples arrive")
    parser.add_argument("--self-check", action="store_true", help="Run offline Wi-Fi PTP state-machine check")
    args = parser.parse_args()

    if args.self_check:
        _run_self_check()
        return

    address = args.address
    if not address:
        found = discover(transport="wifi", timeout=4)
        if not found:
            raise SystemExit("No NeuralBand found on Wi-Fi (UDP 3399). Switch band to white-blink Wi-Fi mode.")
        address = found[0].address
        print(f"Discovered Wi-Fi band: {address}")

    sources = Counter()
    rtts = []
    host_diffs = []
    recorder = Recorder(args.out, sync=True, pose=True) if args.out else None

    with Band.connect(transport="wifi", address=address) as band:
        info = band.query_info()
        print(f"Connected: {info.device_id} (hand={info.hand}, fw={info.firmware})")
        if recorder is not None:
            recorder.__enter__()
        try:
            for block in band.stream(seconds=args.seconds, sync=True):
                if recorder is not None:
                    recorder.write(block)
                now_utc_us = time.time_ns() // 1000
                label = block.sync_source or "unaligned"
                sources[label] += len(block.values)
                if block.sync_rtt_us is not None:
                    rtts.append(block.sync_rtt_us)
                if block.host_time_us:
                    # Compare sample UTC timestamp against this host's CLOCK_REALTIME.
                    # Near zero (~few ms) indicates this host and the band share the same UTC reference.
                    host_diffs.append(now_utc_us - block.host_time_us[-1])
        finally:
            if recorder is not None:
                recorder.__exit__(None, None, None)
        health = band.health()

    summary = _align_summary(sources, rtts, host_diffs)
    summary["health"] = health
    print(json.dumps(summary, indent=2, ensure_ascii=False))
    if args.out:
        (args.out / "ptp_report.json").write_text(
            json.dumps(summary, indent=2, ensure_ascii=False) + "\n", encoding="utf-8"
        )
    if args.require_ptp and not summary["ptp_locked"]:
        raise SystemExit("No PTP-locked samples observed. Check LAN ptp4l master and UDP 319/320 multicast.")


if __name__ == "__main__":
    main()
