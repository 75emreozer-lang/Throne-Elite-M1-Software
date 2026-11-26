//@category Throne
import ghidra.app.script.GhidraScript;
import ghidra.app.decompiler.*;
import ghidra.program.model.listing.*;
import java.io.*;
public class DumpAll extends GhidraScript {
  public void run() throws Exception {
    String[] a=getScriptArgs(); PrintWriter pw=new PrintWriter(new FileWriter(a[0]));
    long lo=Long.decode(a[1]), hi=Long.decode(a[2]);
    DecompInterface di=new DecompInterface(); di.openProgram(currentProgram);
    for (Function f: currentProgram.getFunctionManager().getFunctions(true)) {
      long e=f.getEntryPoint().getOffset(); if (e<lo||e>hi) continue;
      DecompileResults r=di.decompileFunction(f,60,monitor);
      pw.println("// ===== "+f.getName()+" @ "+f.getEntryPoint());
      if (r!=null&&r.decompileCompleted()) pw.println(r.getDecompiledFunction().getC());
    }
    pw.close(); } }
