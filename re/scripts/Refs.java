//@category Throne
import ghidra.app.script.GhidraScript;
import ghidra.program.model.listing.*;
import ghidra.program.model.symbol.*;
import java.io.*;
public class Refs extends GhidraScript {
  public void run() throws Exception {
    String[] a = getScriptArgs(); PrintWriter pw = new PrintWriter(new FileWriter(a[0]));
    FunctionManager fm = currentProgram.getFunctionManager();
    for (int i=1;i<a.length;i++){ String[] p=a[i].split(":"); long base=Long.decode("0x"+p[0]); int len=Integer.decode(p[1]);
      for (int k=0;k<len;k++) for (Reference r: getReferencesTo(toAddr(base+k))) { Function f=fm.getFunctionContaining(r.getFromAddress());
        pw.println(Long.toHexString(base+k)+" <- "+r.getFromAddress()+" "+r.getReferenceType()+" "+(f==null?"?":f.getName()+"@"+f.getEntryPoint())); } }
    pw.close(); } }
