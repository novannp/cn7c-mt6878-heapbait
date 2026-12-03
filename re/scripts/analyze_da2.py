#!/usr/bin/env python3
"""
Analisis DA2 MT6878 — scan patch, fungsi kunci, attack surface.
Bandingkan DA2 TECNO (patched) vs DA2 vulnerable.
"""
import struct, sys, os, hashlib
from collections import OrderedDict

BASE = 0x40000000  # DA2 load address

# Signatures & patterns untuk deteksi
PATTERNS = OrderedDict({
    # --- Patch detections ---
    'heapbait_patch': {
        'desc': 'HeapBait fix (Dest XML file name buffer overflow)',
        'bytes': b'Dest XML file name buffer overflow',
        'type': 'patch',
    },
    'carbonara_patch_arm64': {
        'desc': 'Carbonara fix (ARM64 hash-length hardcode)',
        'bytes': bytes.fromhex('08 00 a8 52 ff 02 08 eb'.replace(' ','')),
        'type': 'patch',
    },
    # --- Key strings ---
    'enter_2nd_da': {
        'desc': 'DA2 entry marker',
        'bytes': b'Enter 2nd-DA',
        'type': 'marker',
    },
    'dpc_call': {
        'desc': 'DPC CALL string (reboot mechanism)',
        'bytes': b'DPC CALL',
        'type': 'marker',
    },
    'cmd_reboot': {
        'desc': 'CMD:REBOOT',
        'bytes': b'CMD:REBOOT',
        'type': 'marker',
    },
    'sla_enabled': {
        'desc': 'DA.SLA=ENABLED',
        'bytes': b'DA.SLA',
        'type': 'marker',
    },
    'server_not_auth': {
        'desc': 'SLA enforcement message',
        'bytes': b'Server is not authenticated',
        'type': 'marker',
    },
    'security_deny': {
        'desc': 'Security deny for partition',
        'bytes': b'Security deny for',
        'type': 'marker',
    },
    'unsupported_cmd': {
        'desc': 'Unknown command guard',
        'bytes': b'Unsupported command',
        'type': 'marker',
    },
    'write_partition': {
        'desc': 'WRITE-PARTITION command',
        'bytes': b'WRITE-PARTITION\x00',
        'type': 'cmd',
    },
    'read_partition': {
        'desc': 'READ-PARTITION command',
        'bytes': b'READ-PARTITION\x00',
        'type': 'cmd',
    },
    'write_private_cert': {
        'desc': 'WRITE-PRIVATE-CERT command',
        'bytes': b'WRITE-PRIVATE-CERT',
        'type': 'cmd',
    },
    'security_set_flash_policy': {
        'desc': 'SECURITY-SET-FLASH-POLICY',
        'bytes': b'SECURITY-SET-FLASH-POLICY',
        'type': 'cmd',
    },
    'set_boot_mode': {
        'desc': 'SET-BOOT-MODE',
        'bytes': b'SET-BOOT-MODE',
        'type': 'cmd',
    },
    'download_host_file': {
        'desc': 'Download host file (fp_read_host_file)',
        'bytes': b'Download host file',
        'type': 'marker',
    },
    'protocol_buffer_overflow': {
        'desc': 'Protocol buffer overflow (read check)',
        'bytes': b'protocol buffer overflow',
        'type': 'patch',
    },
    # --- Heap / alloc ---
    'heap_signatures': {
        'desc': 'calloc signature',
        'bytes': b'calloc',
        'type': 'marker',
    },
    # --- Crypto ---
    'sha256_ref': {
        'desc': 'SHA-256 reference',
        'bytes': b'SHA256',
        'type': 'marker',
    },
    'rsa_ref': {
        'desc': 'RSA reference',
        'bytes': b'RSA',
        'type': 'marker',
    },
    # --- XML ---
    'mxml_error': {
        'desc': 'mxml error handler',
        'bytes': b'mxml:',
        'type': 'marker',
    },
})

# free() primitive pattern: ldp x8, x9, [x0, #-0x10]; str x9, [x8, #0x10]
FREE_ENTRY_PATTERN = bytes.fromhex('e80740a9')  # ldp x8, x9, [x0, #-0x10]
FREE_WRITE_PATTERN = bytes.fromhex('091100f9')  # str x9, [x8, #0x10]

# DPC check: ldr x23, [x0, #8]; ... blr x23
DPC_LDR_CB = bytes.fromhex('1704 40f9')  # ldr x23, [x0, #8]

# malloc/calloc patterns
CALLOC_1_WRAP = bytes.fromhex('01000080d2')  # mov x1, #0 -> bukan, ini mov x1,0

def find_all(data, pattern):
    results = []
    start = 0
    while True:
        idx = data.find(pattern, start)
        if idx < 0:
            break
        results.append(idx)
        start = idx + 1
    return results


def analyze_da2(filepath, label):
    with open(filepath, 'rb') as f:
        data = f.read()

    print(f"\n{'='*70}")
    print(f"DA2 Analysis: {label}")
    print(f"File: {filepath}")
    print(f"Size: {len(data)} bytes ({len(data):#x})")
    print(f"SHA256: {hashlib.sha256(data).hexdigest()}")
    print(f"{'='*70}")

    # Build date
    idx = data.find(b'MTK_DA_v6')
    if idx >= 0:
        bdate = data[idx:idx+40].split(b'\x00')[0]
        print(f"Build: {bdate.decode(errors='replace')}")

    results = {}

    print(f"\n--- Pattern Scan ---")
    for name, pat in PATTERNS.items():
        offsets = find_all(data, pat['bytes'])
        results[name] = offsets
        status = f"FOUND @ {', '.join(f'{BASE+o:#x}' for o in offsets)}" if offsets else "NOT FOUND"
        tag = pat['type'].upper()
        if pat['type'] == 'patch':
            if offsets:
                indicator = "[PATCHED]"
            else:
                indicator = "[VULNERABLE]"
        else:
            indicator = ""
        print(f"  [{tag:6s}] {pat['desc']:45s} {indicator:12s} {status}")

    # Key primitives
    print(f"\n--- Key Primitives ---")

    # free() arbitrary write
    free_locs = find_all(data, FREE_ENTRY_PATTERN)
    print(f"  free() entry (ldp x8,x9,[x0,-0x10]): {len(free_locs)} hits")
    for off in free_locs:
        # check if followed by str x9,[x8,#0x10] within 8 bytes
        region = data[off:off+16]
        if FREE_WRITE_PATTERN in region:
            print(f"    -> {BASE+off:#x}: CONFIRMED free-write primitive")

    # DPC callback load
    dpc_locs = find_all(data, DPC_LDR_CB)
    print(f"  DPC cb load (ldr x23,[x0,#8]): {len(dpc_locs)} hits")
    for off in dpc_locs:
        print(f"    -> {BASE+off:#x}")

    # Look for important addresses in data section
    print(f"\n--- Important Addresses (data references) ---")
    important_addrs = {
        0x40090028: 'DPC struct ptr',
        0x40090030: 'DPC struct (actual)',
        0x40090038: 'DPC cb slot',
        0x40090040: 'DPC arg slot',
        0x40090068: 'fw_info flag',
        0x40090110: 'SLA auth flag',
        0x40090138: 'THE_HEAP',
        0x40090180: 'heap base area',
        0x40090190: 'SENT (freelist sentinel)',
        0x40090198: 'HEAD variable',
        0x40096600: 'storage init gate',
        0x4006c2c0: 'cmd list head',
        0x40002da8: 'reg_func1 (SECURE_CMDS)',
    }
    for addr, desc in important_addrs.items():
        packed = struct.pack('<I', addr)
        locs = find_all(data, packed)
        if locs:
            print(f"  {addr:#010x} ({desc}): {len(locs)} refs")

    # Command strings enumeration
    print(f"\n--- Command Strings ---")
    cmd_prefixes = [b'WRITE-', b'READ-', b'ERASE-', b'FLASH-', b'SECURITY-',
                    b'GET-', b'SET-', b'NOTIFY-', b'REBOOT', b'CMD:', b'UPLOAD-',
                    b'DOWNLOAD-', b'FILE-SYS-', b'HOST-', b'START', b'END',
                    b'PROGRESS-', b'EMMC-']
    found_cmds = set()
    for prefix in cmd_prefixes:
        off = 0
        while True:
            idx = data.find(prefix, off)
            if idx < 0:
                break
            # extract full command name (until \x00 or non-printable)
            end = idx
            while end < len(data) and end < idx + 64:
                b = data[end]
                if b == 0 or b < 0x20 or b > 0x7e:
                    break
                end += 1
            cmd = data[idx:end].decode('ascii', errors='replace')
            if len(cmd) > 3 and len(cmd) < 50:
                found_cmds.add((cmd, BASE + idx))
            off = idx + 1
    for cmd, addr in sorted(found_cmds, key=lambda x: x[0]):
        print(f"  {addr:#010x}: {cmd}")

    return results


def diff_da2(tecno_path, vuln_path, tecno_label, vuln_label):
    with open(tecno_path, 'rb') as f:
        tecno = f.read()
    with open(vuln_path, 'rb') as f:
        vuln = f.read()

    print(f"\n{'='*70}")
    print(f"DIFF: {tecno_label} vs {vuln_label}")
    print(f"Sizes: {len(tecno):#x} vs {len(vuln):#x} (delta {len(tecno)-len(vuln):+#x})")
    print(f"{'='*70}")

    # Diff key strings
    for name, pat in PATTERNS.items():
        t_has = pat['bytes'] in tecno
        v_has = pat['bytes'] in vuln
        if t_has != v_has:
            print(f"  DIFF [{pat['type']:6s}] {pat['desc']}: TECNO={'Y' if t_has else 'N'}, VULN={'Y' if v_has else 'N'}")

    # Count functions (rough: scan for stp x29,x30 prologue)
    prologue = bytes.fromhex('fd7bbfa9')  # stp x29, x30, [sp, #-0x10]!
    t_funcs = len(find_all(tecno, prologue))
    v_funcs = len(find_all(vuln, prologue))
    print(f"\n  Function prologues (stp x29,x30): TECNO={t_funcs}, VULN={v_funcs} (delta {t_funcs-v_funcs:+d})")

    # Scan for added/removed string refs
    print(f"\n  Strings only in TECNO (new/patched code):")
    # crude: find printable strings >= 10 chars in TECNO not in VULN
    tecno_strs = set()
    vuln_strs = set()
    for d, s in [(tecno, tecno_strs), (vuln, vuln_strs)]:
        i = 0
        while i < len(d):
            if 0x20 <= d[i] <= 0x7e:
                j = i
                while j < len(d) and 0x20 <= d[j] <= 0x7e:
                    j += 1
                if j - i >= 12:
                    s.add(d[i:j].decode('ascii'))
                i = j
            else:
                i += 1

    only_tecno = tecno_strs - vuln_strs
    only_vuln = vuln_strs - tecno_strs
    # filter interesting
    keywords = ['overflow', 'buffer', 'security', 'verify', 'auth', 'sign',
                'policy', 'check', 'deny', 'error', 'protect', 'hash',
                'cert', 'xml', 'heap', 'free', 'alloc', 'patch', 'fix']
    for s in sorted(only_tecno):
        if any(k in s.lower() for k in keywords):
            print(f"    + {s}")
    print(f"\n  Strings only in VULN (removed in patch):")
    for s in sorted(only_vuln):
        if any(k in s.lower() for k in keywords):
            print(f"    - {s}")

    # Total unique strings diff
    print(f"\n  Total unique strings (>=12 chars): TECNO={len(tecno_strs)}, VULN={len(vuln_strs)}")
    print(f"  Only in TECNO: {len(only_tecno)}, Only in VULN: {len(only_vuln)}")


if __name__ == '__main__':
    ws = 'C:/CN7c/ws_da_analysis'

    # Analyze TECNO (patched)
    tecno_res = analyze_da2(f'{ws}/da2_tecno_code.bin', 'TECNO CN7c (2026-07-14, PATCHED)')

    # Analyze Lava (vulnerable)
    vuln_res = analyze_da2(f'{ws}/da2_lava_vuln.bin', 'Lava MT6878 (2024-11-19, VULNERABLE)')

    # Diff
    diff_da2(f'{ws}/da2_tecno_code.bin', f'{ws}/da2_lava_vuln.bin',
             'TECNO 2026-07', 'Lava 2024-11')
