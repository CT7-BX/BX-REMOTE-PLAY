#!/usr/bin/env python3
"""Validate PS4 pairing PKG SFO metadata and icon before packaging."""
import pathlib
import re
import struct
import sys

root = pathlib.Path(__file__).resolve().parents[2]
sys.path.insert(0, str(root / "ps4-agent" / "tools"))
from verify_package import parse_sfo


def validate_version(key, value):
    if not isinstance(value, str) or not re.fullmatch(r"\d{2}\.\d{2}", value):
        raise ValueError(f"{key}: invalid PS4 version format {value!r}")
    major, minor = (int(part) for part in value.split("."))
    if (major, minor) < (1, 0):
        raise ValueError(f"{key}: minimum supported metadata version is 01.00, got {value}")


def verify(sfo_path, icon_path):
    sfo = parse_sfo(pathlib.Path(sfo_path).read_bytes())
    expected = {
        "TITLE_ID": "BRPM00001",
        "CONTENT_ID": "IV0000-BRPM00001_00-BXREMOTEPAIR0001",
        "APP_VER": "01.26",
        "VERSION": "01.26",
        "CATEGORY": "gd",
        "TITLE": "BX Remote Play - Dashboard",
    }
    for key, value in expected.items():
        if sfo.get(key) != value:
            raise ValueError(f"{key}: expected {value!r}, got {sfo.get(key)!r}")
    validate_version("APP_VER", sfo["APP_VER"])
    validate_version("VERSION", sfo["VERSION"])

    data = pathlib.Path(icon_path).read_bytes()
    if data[:8] != b"\x89PNG\r\n\x1a\n":
        raise ValueError("bad icon PNG")
    if len(data) < 33 or struct.unpack(">IIBBBBB", data[16:29]) != (512, 512, 8, 2, 0, 0, 0):
        raise ValueError("expected 512x512 RGB icon with no alpha")
    print("Native pairing proof PKG metadata verified.")


if __name__ == "__main__":
    if len(sys.argv) != 3:
        raise SystemExit("Usage: verify_native_pkg_strict.py param.sfo icon0.png")
    verify(sys.argv[1], sys.argv[2])
