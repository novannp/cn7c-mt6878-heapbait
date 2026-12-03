// Decompile target functions to files
//@category Analysis
import ghidra.app.script.GhidraScript;
import ghidra.app.decompiler.DecompInterface;
import ghidra.app.decompiler.DecompileResults;
import ghidra.program.model.listing.Function;
import ghidra.program.model.listing.FunctionManager;
import ghidra.program.model.address.Address;
import ghidra.util.task.ConsoleTaskMonitor;
import java.io.File;
import java.io.FileWriter;
import java.io.PrintWriter;

public class DecompileDump extends GhidraScript {
    @Override
    public void run() throws Exception {
        String outDir = "C:/CN7c/penumbra-new/re/da2/ghidra";
        File dir = new File(outDir);
        if (!dir.exists()) dir.mkdirs();

        FunctionManager fm = currentProgram.getFunctionManager();

        PrintWriter fw = new PrintWriter(new FileWriter(outDir + "/functions.txt"));
        for (Function fn : fm.getFunctions(true)) {
            fw.printf("0x%X  %s%n", fn.getEntryPoint().getOffset(), fn.getName());
        }
        fw.close();

        long[] targets = { 0x40034f44L, 0x40034f00L, 0x40007a50L, 0x400095c8L,
                           0x40003518L, 0x4003c4b0L, 0x4003bbbcL, 0x40010e94L };

        DecompInterface decomp = new DecompInterface();
        decomp.openProgram(currentProgram);
        ConsoleTaskMonitor monitor = new ConsoleTaskMonitor();

        for (long t : targets) {
            Address addr = toAddr(t);
            Function fn = fm.getFunctionContaining(addr);
            String out = String.format("%s/decomp_0x%X.c", outDir, t);
            PrintWriter w = new PrintWriter(new FileWriter(out));
            if (fn == null) {
                w.printf("// no function at 0x%X%n", t);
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
            println("DECOMPILED 0x" + Long.toHexString(t) + " -> " + (fn == null ? "null" : fn.getName()));
        }
        println("DONE");
    }
}