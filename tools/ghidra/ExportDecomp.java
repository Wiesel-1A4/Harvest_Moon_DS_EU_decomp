// Post-analysis script: decompile every function to <outdir>/<address>.c (parallel).
// args: <outdir>
//@category HMDS
import ghidra.app.decompiler.*;
import ghidra.app.decompiler.parallel.*;
import ghidra.app.script.GhidraScript;
import ghidra.program.model.listing.*;
import ghidra.util.task.TaskMonitor;

import java.nio.charset.StandardCharsets;
import java.nio.file.*;
import java.util.*;

public class ExportDecomp extends GhidraScript {
    @Override
    public void run() throws Exception {
        Path out = Paths.get(getScriptArgs()[0]);
        Files.createDirectories(out);
        List<Function> funcs = new ArrayList<>();
        currentProgram.getFunctionManager().getFunctions(true).forEach(funcs::add);
        println("ExportDecomp: " + funcs.size() + " functions");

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
        cb.setTimeout(60);
        try {
            List<Integer> done = ParallelDecompiler.decompileFunctions(cb, funcs, monitor);
            println("ExportDecomp: wrote " + done.size());
        } finally {
            cb.dispose();
        }
    }
}
