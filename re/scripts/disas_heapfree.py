"""Disassemble free entry (0x4000c7b4) + heap_free (0x4000c7cc) DA2."""
from capstone import Cs, CS_ARCH_ARM64, CS_MODE_LITTLE_ENDIAN

from pathlib import Path
_DA2 = Path(__file__).resolve().parents[2] / "da" / "dumps" / "da2_tecno.bin"
data = open(_DA2, "rb").read()
BASE = 0x40000000
md = Cs(CS_ARCH_ARM64, CS_MODE_LITTLE_ENDIAN)

print("=== free entry + heap_free (0x4000c7b4 - 0x4000ca00) ===")
for insn in md.disasm(data[0xc7b4:0xca00], BASE + 0xc7b4):
    print(f"0x{insn.address:X}: {insn.mnemonic:8s} {insn.op_str}")
