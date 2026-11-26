// Ghidra headless script: decompile callers of HID APIs (transitively) and dump C.
//@category Throne
import ghidra.app.script.GhidraScript;
import ghidra.app.decompiler.*;
import ghidra.program.model.listing.*;
import ghidra.program.model.symbol.*;
import ghidra.program.model.address.*;
import java.io.*;
import java.util.*;

public class DumpHid extends GhidraScript {
    @Override
    public void run() throws Exception {
        String[] args = getScriptArgs();
        String outDir = args.length > 0 ? args[0] : "/tmp/ghidra_out";
        int maxDepth = args.length > 1 ? Integer.parseInt(args[1]) : 3;
        new File(outDir).mkdirs();

        String[] targets = {"HidD_SetFeature", "HidD_GetFeature", "WriteFile", "ReadFile",
                            "HidD_GetAttributes", "HidP_GetCaps", "SetupDiGetClassDevsW",
                            "HidD_SetOutputReport", "HidD_GetInputReport"};
        Set<Function> seeds = new LinkedHashSet<>();
        SymbolTable st = currentProgram.getSymbolTable();
        FunctionManager fm = currentProgram.getFunctionManager();
        PrintWriter idx = new PrintWriter(new FileWriter(outDir + "/index.txt"));

        for (String t : targets) {
            for (Symbol s : st.getSymbols(t)) {
                for (Reference r : getReferencesTo(s.getAddress())) {
                    Function f = fm.getFunctionContaining(r.getFromAddress());
                    if (f != null) { seeds.add(f); idx.println(t + " <- " + f.getName() + " @ " + f.getEntryPoint()); }
                    // thunks / IAT pointers
                    for (Reference r2 : getReferencesTo(r.getFromAddress())) {
                        Function f2 = fm.getFunctionContaining(r2.getFromAddress());
                        if (f2 != null) { seeds.add(f2); idx.println(t + " <<- " + f2.getName() + " @ " + f2.getEntryPoint()); }
                    }
                }
            }
        }
        // transitive callers
        Map<Function,Integer> depth = new LinkedHashMap<>();
        Deque<Function> q = new ArrayDeque<>();
        for (Function f : seeds) { depth.put(f, 0); q.add(f); }
        while (!q.isEmpty()) {
            Function f = q.poll();
            int d = depth.get(f);
            if (d >= maxDepth) continue;
            for (Function c : f.getCallingFunctions(monitor)) {
                if (!depth.containsKey(c)) { depth.put(c, d + 1); q.add(c); }
            }
        }
        idx.println("TOTAL " + depth.size());
        for (Map.Entry<Function,Integer> e : depth.entrySet())
            idx.println("D" + e.getValue() + " " + e.getKey().getName() + " @ " + e.getKey().getEntryPoint() + " size=" + e.getKey().getBody().getNumAddresses());
        idx.close();

        DecompInterface di = new DecompInterface();
        di.openProgram(currentProgram);
        PrintWriter all = new PrintWriter(new FileWriter(outDir + "/hid_funcs.c"));
        for (Map.Entry<Function,Integer> e : depth.entrySet()) {
            Function f = e.getKey();
            DecompileResults res = di.decompileFunction(f, 120, monitor);
            all.println("// ===== D" + e.getValue() + " " + f.getName() + " @ " + f.getEntryPoint());
            if (res != null && res.decompileCompleted()) all.println(res.getDecompiledFunction().getC());
            else all.println("// decompile failed");
        }
        all.close();
    }
}
