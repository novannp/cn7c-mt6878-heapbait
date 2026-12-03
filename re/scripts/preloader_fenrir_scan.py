"""
Scan preloader_cn7c for ADRP+ADD xrefs to fenrir-relevant strings.
VA = file_off - 0x100 + 0x100000 (GFH code @ file 0x100, load 0x100000).
"""
from capstone import Cs, CS_ARCH_ARM64, CS_MODE_LITTLE_ENDIAN
from pathlib import Path

PL = Path(r"C:\CN7c\firmware\SPFlash_CN7c-16.3.0.160SP03_OP005PF001M1\preloader_cn7c_h788.bin")
d = PL.read_bytes()
BASE = 0x100000
CODE_OFF = 0x100
code = d[CODE_OFF : CODE_OFF + 0xA0000]
md = Cs(CS_ARCH_ARM64, CS_MODE_LITTLE_ENDIAN)

STRINGS = {
    "img_auth_required": 0xA1DB6,
    "bl2_ext": 0xAB866,
    "load BL2": 0xAB880,  # after bl2_ext\0
    "unlocked": 0xA5A3C,
    "lock_state": 0x9B578,  # inside seccfg string block
    "img_auth_load_sig": 0x9B8DC,
    "PART": 0x9B3EC,
    "send_da": 0xA785B,
}


def file_to_va(foff: int) -> int:
    return BASE + foff - CODE_OFF


def decode_adrp_add(insns, i) -> int | None:
    if i + 1 >= len(insns):
        return None
    a, b = insns[i], insns[i + 1]
    if a.mnemonic != "adrp" or b.mnemonic != "add":
        return None
    if not a.op_str.startswith("x") or ", " not in b.op_str:
        return None
    rd_a = a.op_str.split(",")[0]
    parts = b.op_str.split(", ")
    if len(parts) < 3 or parts[0] != rd_a or parts[1] != rd_a:
        return None
    page = a.address & ~0xFFF
    imm = int(parts[2].lstrip("#"), 0) if parts[2].startswith("#") else 0
    return page + imm


def main():
    insns = list(md.disasm(code, BASE + CODE_OFF))
    targets = {name: file_to_va(off) for name, off in STRINGS.items()}

  # collect adrp+add -> addr
    refs: dict[int, list[int]] = {v: [] for v in targets.values()}
    for i in range(len(insns) - 1):
        addr = decode_adrp_add(insns, i)
        if addr is None:
            continue
        for va in refs:
            if abs(addr - va) < 64:
                refs[va].append(insns[i].address)

    print(f"Preloader: {PL.name} ({len(d)} bytes)")
    print(f"Code scan: {len(insns)} insns @ VA 0x{BASE+CODE_OFF:X}\n")
    for name, foff in STRINGS.items():
        va = file_to_va(foff)
        hit = refs.get(va, [])
        snip = d[foff : foff + 48].split(b"\x00")[0]
        print(f"{name} @ file {foff:#x} VA {va:#x}")
        print(f"  str: {snip!r}")
        print(f"  adrp+add refs ({len(hit)}):", ", ".join(hex(x) for x in hit[:12]) or "(none)")
        print()

  # window around bl2_ext refs
    bl2_va = file_to_va(STRINGS["bl2_ext"])
    bl2_refs = refs.get(bl2_va, [])
    if bl2_refs:
        pc = bl2_refs[0]
        idx = next(j for j, x in enumerate(insns) if x.address == pc)
        print("=== disasm @ first bl2_ext ref (±20) ===")
        for ins in insns[max(0, idx - 20) : idx + 35]:
            mark = ">" if ins.address == pc else " "
            print(f"{mark} 0x{ins.address:X}: {ins.mnemonic:8s} {ins.op_str}")

    # search 'unlocked' substrings in whole binary for policy strings
    print("\n=== policy-ish strings (sample) ===")
    for pat in [b"img_auth", b"lock_state", b"unlock", b"bl2_ext", b"verify", b"auth_required"]:
        c = d.count(pat)
        if c:
            print(f"  {pat!r}: {c} occurrence(s)")


if __name__ == "__main__":
    main()