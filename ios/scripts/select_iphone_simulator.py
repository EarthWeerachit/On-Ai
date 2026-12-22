#!/usr/bin/env python3

import json
import re
import subprocess
import sys
from typing import Any


def select_iphone_simulator(simulator_data: dict[str, Any]) -> str:
    candidates: list[tuple[tuple[int, ...], str, str]] = []

    for runtime, devices in simulator_data.get("devices", {}).items():
        match = re.search(r"iOS-(\d+(?:-\d+)*)$", runtime)
        if match is None:
            continue

        runtime_version = tuple(int(part) for part in match.group(1).split("-"))
        for device in devices:
            if (
                device.get("isAvailable") is True
                and device.get("name", "").startswith("iPhone")
                and device.get("udid")
            ):
                candidates.append(
                    (runtime_version, device["name"], device["udid"])
                )

    if not candidates:
        raise ValueError("No available iPhone Simulator destination was found.")

    return max(candidates)[2]


def main() -> int:
    result = subprocess.run(
        ["xcrun", "simctl", "list", "devices", "available", "-j"],
        check=True,
        capture_output=True,
        text=True,
    )
    try:
        print(select_iphone_simulator(json.loads(result.stdout)))
    except (ValueError, json.JSONDecodeError) as error:
        print(f"Simulator discovery failed: {error}", file=sys.stderr)
        return 1
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
