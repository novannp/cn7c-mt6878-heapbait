// Create functions at handler addresses then decompile them
//@category Analysis
import ghidra.app.script.GhidraScript;
import ghidra.app.decompiler.DecompInterface;
import ghidra.app.decompiler.DecompileResults;
import ghidra.program.model.listing.Function;
import ghidra.program.model.listing.FunctionManager;
import ghidra.program.model.address.Address;
import ghidra.program.model.address.AddressSet;
import ghidra.util.task.ConsoleTaskMonitor;
import java.io.File;
import java.io.FileWriter;
import java.io.PrintWriter;

public class DecompileHandlers extends GhidraScript {
    @Override
    public void run() throws Exception {
        String outDir = "C:/CN7c/penumbra-new/re/da2/ghidra";
        long[] addrs = { 0x40007d54L, 0x40007674L, 0x40007898L, 0x40007f18L,
                         0x40004f48L, 0x40008b00L, 0x4000367cL, 0x40004600L,
                         0x40004ab0L, 0x40004c80L, 0x40005910L, 0x400051b4L,
                         0x40005414L, 0x400063e8L, 0x40003c68L, 0x4000915cL };
        FunctionManager fm = currentProgram.getFunctionManager();
        DecompInterface decomp = new DecompInterface();
        decomp.openProgram(currentProgram);
        ConsoleTaskMonitor monitor = new ConsoleTaskMonitor();

        for (long t : addrs) {
            Address addr = toAddr(t);
            Function fn = fm.getFunctionContaining(addr);
            if (fn == null) {
                // disassemble then create function
                disassemble(addr);
                fn = createFunction(addr, "HANDLER_" + Long.toHexString(t));
            }
            String out = String.format("%s/handler_0x%X.c", outDir, t);
            PrintWriter w = new PrintWriter(new FileWriter(out));
            if (fn == null) {
                w.printf("// failed to create function at 0x%X%n", t);
            } else {
                DecompileResults res = decomp.decompileFunction(fn, 60, monitor);
                if (res != null && res.getDecompiledFunction() != null) {
                    w.printf("// function: %s @ 0x%X%n", fn.getName(), fn.getEntryPoint().getOffset());
                    w.print(res.getDecompiledFunction().getC());
                } else {
                    w.printf("// decompile failed for 0x%X%n", t);
                }
            }
            w.close();
            println("HANDLER 0x" + Long.toHexString(t) + " -> " + (fn == null ? "null" : fn.getName()));
        }
        println("DONE");
    }
}