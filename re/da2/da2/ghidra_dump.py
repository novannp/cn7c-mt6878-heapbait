# Ghidra post-script: dump functions + decompile targets
# @category Analysis
import os

from ghidra.app.decompiler import DecompInterface
from ghidra.util.task import ConsoleTaskMonitor
from ghidra.program.model.address import AddressSet

OUTDIR = r"C:/CN7c/penumbra-new/re/da2/ghidra"
if not os.path.exists(OUTDIR):
    os.makedirs(OUTDIR)

program = getCurrentProgram()
base = program.getImageBase().getOffset()
listing = program.getListing()
fm = program.getFunctionManager()

# 1. Dump all functions
funcs = fm.getFunctions(True)
with open(os.path.join(OUTDIR, "functions.txt"), "w") as f:
    for fn in funcs:
        f.write("0x%X  %s\n" % (fn.getEntryPoint().getOffset(), fn.getName()))

# 2. Decompile targets
targets = [
    0x4000bc78,  # command dispatch (da/command)
    0x40002da8,  # command registration (CMD:WRITE-PRIVATE-CERT xref)
    0x40007d54,  # cmd_set_cert_file handler
    0x40035bf0,  # fp_read_host_file
    0x40035944,  # Dest XML overflow check
    0x40013ba4,  # mxml find node (da/command lookup)
    0x40013540,
]

monitor = ConsoleTaskMonitor()
decomp = DecompInterface()
decomp.openProgram(program)

for t in targets:
    addr = toAddr(t)
    fn = fm.getFunctionContaining(addr)
    out = os.path.join(OUTDIR, "decomp_0x%X.c" % t)
    if fn is None:
        with open(out, "w") as f:
            f.write("// no function at 0x%X\n" % t)
        continue
    results = decomp.decompileFunction(fn, 60, monitor)
    d = results.getDecompiledFunction()
    if d is None:
        with open(out, "w") as f:
            f.write("// decompile failed for 0x%X (%s)\n" % (t, fn.getName()))
        continue
    c = d.getC()
    with open(out, "w") as f:
        f.write("// function: %s @ 0x%X\n" % (fn.getName(), fn.getEntryPoint().getOffset()))
        f.write(c)
    print("DECOMPILED 0x%X -> %s" % (t, fn.getName()))

print("DONE")