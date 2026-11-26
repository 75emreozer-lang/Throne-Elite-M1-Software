// Dump all defined strings with addresses and the functions referencing them.
//@category Throne
import ghidra.app.script.GhidraScript;
import ghidra.program.model.listing.*;
import ghidra.program.model.symbol.*;
import java.io.*;

public class DumpStrings extends GhidraScript {
    @Override
    public void run() throws Exception {
        String[] args = getScriptArgs();
        String out = args.length > 0 ? args[0] : "/tmp/strings.txt";
        PrintWriter pw = new PrintWriter(new FileWriter(out));
        FunctionManager fm = currentProgram.getFunctionManager();
        DataIterator it = currentProgram.getListing().getDefinedData(true);
        while (it.hasNext()) {
            Data d = it.next();
            if (!d.hasStringValue()) continue;
            String v = String.valueOf(d.getValue()).replace("\n", "\\n").replace("\r", "\\r");
            StringBuilder refs = new StringBuilder();
            for (Reference r : getReferencesTo(d.getAddress())) {
                Function f = fm.getFunctionContaining(r.getFromAddress());
                refs.append(f != null ? f.getName() : r.getFromAddress().toString()).append(",");
            }
            pw.println(d.getAddress() + "\t" + v + "\t[" + refs + "]");
        }
        pw.close();
    }
}
