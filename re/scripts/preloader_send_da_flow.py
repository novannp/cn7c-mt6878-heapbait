#!/usr/bin/env python3
"""Print send_da gate summary from CN7c preloader (static disasm)."""
from pathlib import Path

PL = Path(r"C:\CN7c\firmware\SPFlash_CN7c-16.3.0.160SP03_OP005PF001M1\preloader_cn7c_h788.bin")

GATES = """
send_da @ 0x106E6C (preloader USB cmd 0xD7)
  read addr, length, sig_len → download 0x40200000
  0x106F50  da_policy_chk @ 0x190AB8  (target_config @ 0x1F80998)
            w0==0 → 0x107018 (status 0, SHORT-CIRCUIT?)
            w0!=0 → SLA @ 0x17CC50 → fail → 0x7024 @ 0x106F68
  0x107054  da_sig_verify @ 0x17CC3C(sig_len in w3)
            sig_len must be 0x100 else return -1
            else RSA @ 0x18B850
            verify fail → 0x7024 @ 0x10705C
Return status: w25 @ 0x107084 → 0x107198
"""

def main():
    size = PL.stat().st_size
    print(f"Binary: {PL.name} ({size} bytes)")
    print(GATES)

if __name__ == "__main__":
    main()