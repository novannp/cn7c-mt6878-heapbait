//@category Analysis
import ghidra.app.script.GhidraScript;
import ghidra.app.decompiler.*;
import ghidra.program.model.listing.*;
import ghidra.util.task.ConsoleTaskMonitor;
import java.io.*;

public class DecompileDA1b extends GhidraScript {
    public void run() throws Exception {
        String outDir = "C:/CN7c/penumbra-new/re/da2/ghidra_da1";
        FunctionManager fm = currentProgram.getFunctionManager();
        DecompInterface decomp = new DecompInterface();
        decomp.openProgram(currentProgram);
        ConsoleTaskMonitor monitor = new ConsoleTaskMonitor();
        long[] targets = { 0x020030e0L, 0x020032ccL, 0x02003428L, 0x020091c44L };
        for (long t : targets) {
            Function fn = fm.getFunctionContaining(toAddr(t));
            String out = String.format("%s/disp_0x%X.c", outDir, t);
            PrintWriter w = new PrintWriter(new FileWriter(out));
            if (fn == null) { w.printf("// null @ 0x%X%n", t); }
            else {
                DecompileResults r = decomp.decompileFunction(fn, 60, monitor);
                if (r != null && r.getDecompiledFunction() != null) {
                    w.printf("// %s @ 0x%X%n", fn.getName(), fn.getEntryPoint().getOffset());
                    w.print(r.getDecompiledFunction().getC());
                } else { w.printf("// fail @ 0x%X%n", t); }
            }
            w.close();
            println("DONE 0x" + Long.toHexString(t) + " -> " + (fn==null?"null":fn.getName()));
        }
    }
}
