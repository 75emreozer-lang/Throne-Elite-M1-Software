// Decompile functions by address list and/or functions referencing given strings; dump memory ranges.
//@category Throne
import ghidra.app.script.GhidraScript;
import ghidra.app.decompiler.*;
import ghidra.program.model.listing.*;
import ghidra.program.model.symbol.*;
import ghidra.program.model.address.*;
import java.io.*;
import java.util.*;

public class Decomp extends GhidraScript {
    // args: outFile  then items: "fn:ADDR" | "str:TEXT" | "mem:ADDR:LEN" | "callers:ADDR"
    @Override
    public void run() throws Exception {
        String[] args = getScriptArgs();
        PrintWriter pw = new PrintWriter(new FileWriter(args[0]));
        FunctionManager fm = currentProgram.getFunctionManager();
        DecompInterface di = new DecompInterface();
        di.openProgram(currentProgram);
        Set<Function> fns = new LinkedHashSet<>();
        for (int i = 1; i < args.length; i++) {
            String a = args[i];
            if (a.startsWith("fn:")) {
                Function f = fm.getFunctionContaining(toAddr(a.substring(3)));
                if (f != null) fns.add(f);
            } else if (a.startsWith("callers:")) {
                Function f = fm.getFunctionContaining(toAddr(a.substring(8)));
                if (f != null) for (Function c : f.getCallingFunctions(monitor)) pw.println("// CALLER of " + f.getName() + ": " + c.getName() + " @ " + c.getEntryPoint());
            } else if (a.startsWith("str:")) {
                String needle = a.substring(4);
                DataIterator it = currentProgram.getListing().getDefinedData(true);
                while (it.hasNext()) {
                    Data d = it.next();
                    if (!d.hasStringValue()) continue;
                    if (!String.valueOf(d.getValue()).equals(needle)) continue;
                    for (Reference r : getReferencesTo(d.getAddress())) {
                        Function f = fm.getFunctionContaining(r.getFromAddress());
                        pw.println("// STRREF '" + needle + "' @" + d.getAddress() + " from " + r.getFromAddress() + " in " + (f == null ? "?" : f.getName()));
                        if (f != null) fns.add(f);
                    }
                }
            } else if (a.startsWith("mem:")) {
                String[] p = a.split(":");
                Address ad = toAddr(p[1]);
                int len = Integer.decode(p[2]);
                byte[] b = getBytes(ad, len);
                StringBuilder sb = new StringBuilder("// MEM " + p[1] + " len " + len + "\n");
                for (int k = 0; k < b.length; k++) {
                    if (k % 16 == 0) sb.append(String.format("%n%08x: ", ad.getOffset() + k));
                    sb.append(String.format("%02x ", b[k] & 0xff));
                }
                pw.println(sb);
            }
        }
        for (Function f : fns) {
            DecompileResults res = di.decompileFunction(f, 180, monitor);
            pw.println("// ===== " + f.getName() + " @ " + f.getEntryPoint());
            pw.println(res != null && res.decompileCompleted() ? res.getDecompiledFunction().getC() : "// failed");
        }
        pw.close();
    }
}
