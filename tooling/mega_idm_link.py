#!/usr/bin/env python3
"""Ambil URL unduhan langsung Mega (untuk IDM) dari link publik mega.nz/file/...#key"""
import argparse
import base64
import json
import random
import re
import struct
import sys

import requests
from Crypto.Cipher import AES
from Crypto.Util.Padding import unpad

DEFAULT_CN7C = (
    "https://mega.nz/file/Yx5BWA4T#FkbzwScf9S1pwNvh5E8WjD-1vsNtrOSNAyyeKq8sBwA"
)


def b64url_decode(s: str) -> bytes:
    s = s.replace("-", "+").replace("_", "/")
    pad = (4 - len(s) % 4) % 4
    return base64.b64decode(s + "=" * pad)


def str_to_a32(b: bytes) -> list[int]:
    if len(b) % 4:
        b += b"\0" * (4 - len(b) % 4)
    return list(struct.unpack(">%dI" % (len(b) // 4), b))


def prepare_key(key_str: str) -> list[int]:
    return str_to_a32(b64url_decode(key_str))


def decrypt_attr(attr_b64: str, key: list[int]) -> dict | None:
    try:
        raw = base64.b64decode(attr_b64)
        aes_key = struct.pack(
            ">8I", key[0], key[1], key[4], key[5], key[2], key[3], key[6], key[7]
        )
        cipher = AES.new(aes_key, AES.MODE_CBC, raw[:16])
        plain = unpad(cipher.decrypt(raw[16:]), 16)
        if not plain.startswith(b"MEGA"):
            return None
        return json.loads(plain[4 : plain.index(b"\x00")].decode("utf-8"))
    except Exception:
        return None


def mega_api(payload: list) -> list:
    seq = random.randint(1, 2**31 - 1)
    url = f"https://g.api.mega.co.nz/cs?id={seq}"
    r = requests.post(url, json=payload, timeout=120)
    r.raise_for_status()
    data = r.json()
    if isinstance(data, int) and data < 0:
        raise RuntimeError(f"Mega API error code {data}")
    return data


def parse_public_file_url(url: str) -> tuple[str, str]:
    url = url.strip()
    m = re.match(r"https?://mega\.nz/file/([^#]+)#(.+)", url)
    if not m:
        m = re.match(r"https?://mega\.nz/#!([^!]+)!(.+)", url)
    if not m:
        raise ValueError("Format harus mega.nz/file/HANDLE#KEY atau #!HANDLE!KEY")
    return m.group(1), m.group(2)


def get_direct_download(public_url: str) -> dict:
    handle, key_str = parse_public_file_url(public_url)
    key = prepare_key(key_str)
    resp = mega_api([{"a": "g", "g": 1, "p": handle}])
    if not resp or not isinstance(resp[0], dict):
        raise RuntimeError(f"Respons tidak valid: {resp!r}")
    node = resp[0]
    if "g" not in node:
        err = node.get("e", node)
        raise RuntimeError(f"Tidak ada URL unduhan: {err}")
    attrs = decrypt_attr(node["at"], key)
    size = node.get("s") or (attrs or {}).get("s", 0)
    name = (attrs or {}).get("n", f"mega_{handle}.bin")
    direct = node["g"]
    if direct.startswith("http://"):
        direct = "https://" + direct[len("http://") :]
    return {
        "name": name,
        "size": int(size),
        "direct_url": direct,
        "handle": handle,
    }


def main() -> int:
    ap = argparse.ArgumentParser(description="Generate direct Mega URL for IDM")
    ap.add_argument("url", nargs="?", default=DEFAULT_CN7C, help="Public Mega file link")
    ap.add_argument("-o", "--out", help="Write URL only to file")
    ap.add_argument("--json", action="store_true")
    args = ap.parse_args()
    try:
        info = get_direct_download(args.url)
    except Exception as e:
        print(f"ERROR: {e}", file=sys.stderr)
        return 1

    if args.json:
        print(json.dumps(info, indent=2))
    else:
        gb = info["size"] / (1024**3)
        print(f"File: {info['name']}")
        print(f"Size: {info['size']} bytes ({gb:.2f} GB)")
        print()
        print("=== URL untuk IDM (Add URL) ===")
        print(info["direct_url"])
        print()
        print("Catatan: link biasanya kedaluwarsa ~6 jam; quota Mega tetap per IP.")

    if args.out:
        with open(args.out, "w", encoding="utf-8") as f:
            f.write(info["direct_url"] + "\n")

    return 0


if __name__ == "__main__":
    raise SystemExit(main())