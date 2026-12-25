// Post-analysis script for mwccarm.exe: decompile every function to <outdir>/<va>.c and write
// <outdir>/strings.txt (every defined string with the functions that reference it).
// args: <outdir>
//@category HMDS
import ghidra.app.decompiler.*;
import ghidra.app.decompiler.parallel.*;
import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.Address;
import ghidra.program.model.listing.*;
import ghidra.program.model.symbol.Reference;
import ghidra.util.task.TaskMonitor;

import java.nio.charset.StandardCharsets;
import java.nio.file.*;
import java.util.*;

public class ExportMwcc extends GhidraScript {
    @Override
    public void run() throws Exception {
        Path out = Paths.get(getScriptArgs()[0]);
        Files.createDirectories(out);

        StringBuilder sb = new StringBuilder();
        DataIterator it = currentProgram.getListing().getDefinedData(true);
        while (it.hasNext()) {
            Data d = it.next();
            if (!d.hasStringValue()) continue;
            Set<String> fs = new TreeSet<>();
            for (Reference r : getReferencesTo(d.getAddress())) {
                Function f = getFunctionContaining(r.getFromAddress());
                fs.add(f == null ? r.getFromAddress().toString() : f.getEntryPoint().toString());
            }
            String v = String.valueOf(d.getValue()).replace("\n", "\\n");
            sb.append(d.getAddress()).append('\t').append(String.join(",", fs)).append('\t').append(v).append('\n');
        }
        Files.write(out.resolve("strings.txt"), sb.toString().getBytes(StandardCharsets.UTF_8));

        StringBuilder cg = new StringBuilder();
        List<Function> funcs = new ArrayList<>();
        currentProgram.getFunctionManager().getFunctions(true).forEach(funcs::add);
        for (Function f : funcs) {
            cg.append(f.getEntryPoint()).append('\t');
            List<String> cs = new ArrayList<>();
            for (Function c : f.getCalledFunctions(monitor)) cs.add(c.getEntryPoint().toString());
            cg.append(String.join(",", cs)).append('\n');
        }
        Files.write(out.resolve("callgraph.txt"), cg.toString().getBytes(StandardCharsets.UTF_8));
        println("ExportMwcc: " + funcs.size() + " functions");

        DecompilerCallback<Integer> cb = new DecompilerCallback<>(currentProgram, new DecompileConfigurer() {
            @Override
            public void configure(DecompInterface d) {
                DecompileOptions o = new DecompileOptions();
                o.grabFromProgram(currentProgram);
                d.setOptions(o);
                d.toggleCCode(true);
                d.toggleSyntaxTree(false);
                d.setSimplificationStyle("decompile");
            }
        }) {
            @Override
            public Integer process(DecompileResults r, TaskMonitor m) throws Exception {
                Function f = r.getFunction();
                String name = String.format("%08x.c", f.getEntryPoint().getOffset());
                String body = r.decompileCompleted() ? r.getDecompiledFunction().getC()
                                                     : "/* decompile failed: " + r.getErrorMessage() + " */\n";
                Files.write(out.resolve(name), body.getBytes(StandardCharsets.UTF_8));
                return 1;
            }
        };
        cb.setTimeout(120);
        try {
            List<Integer> done = ParallelDecompiler.decompileFunctions(cb, funcs, monitor);
            println("ExportMwcc: wrote " + done.size());
        } finally {
            cb.dispose();
        }
    }
}
