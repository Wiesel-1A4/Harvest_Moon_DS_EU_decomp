// Pre-analysis script: lay out memory and create functions/labels from a dsd config.
// args: <dsd arm9 config dir> <extract arm9 dir>
//@category HMDS
import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.Address;
import ghidra.program.model.lang.Register;
import ghidra.program.model.listing.Function;
import ghidra.program.model.mem.Memory;
import ghidra.program.model.mem.MemoryBlock;
import ghidra.program.model.symbol.SourceType;
import ghidra.app.cmd.disassemble.ArmDisassembleCommand;

import java.io.*;
import java.math.BigInteger;
import java.nio.file.*;
import java.util.*;
import java.util.regex.*;

public class DsdSetup extends GhidraScript {
    static final Pattern SYM = Pattern.compile("^(\\S+) kind:(\\w+)(?:\\(([^)]*)\\))? addr:0x([0-9a-fA-F]+)");

    @Override
    public void run() throws Exception {
        String[] a = getScriptArgs();
        Path cfg = Paths.get(a[0]);
        Path ext = Paths.get(a[1]);
        Memory mem = currentProgram.getMemory();

        // main RAM .bss after the loaded image, ITCM and DTCM
        long imageEnd = 0x02000000L + mem.getBlock(toAddr(0x02000000L)).getSize();
        mem.createUninitializedBlock("bss", toAddr(imageEnd), 0x022C2080L - imageEnd, false);
        addFileBlock(mem, "itcm", 0x01FF8000L, ext.resolve("itcm.bin"));
        addFileBlock(mem, "dtcm", 0x027E0000L, ext.resolve("dtcm.bin"));
        MemoryBlock io = mem.createUninitializedBlock("io", toAddr(0x04000000L), 0x1100000L, false);
        io.setVolatile(true);

        // Parse everything first; set every function's ARM/Thumb mode before disassembling anything,
        // otherwise flow from one function into the next creates instructions that block the context write.
        List<String[]> funcs = new ArrayList<>();  // {name, addr, thumb}
        List<String[]> labels = new ArrayList<>();
        for (String sub : new String[] {"", "itcm", "dtcm"}) {
            Path p = sub.isEmpty() ? cfg.resolve("symbols.txt") : cfg.resolve(sub).resolve("symbols.txt");
            if (!Files.exists(p)) continue;
            for (String line : Files.readAllLines(p)) {
                int c = line.indexOf("//");
                if (c >= 0) line = line.substring(0, c);
                Matcher m = SYM.matcher(line.trim());
                if (!m.find()) continue;
                String name = m.group(1), kind = m.group(2), opts = m.group(3) == null ? "" : m.group(3);
                if (kind.equals("function")) funcs.add(new String[] {name, m.group(4), opts.contains("thumb") ? "1" : "0"});
                else if (kind.equals("data") || kind.equals("bss")) labels.add(new String[] {name, m.group(4)});
            }
        }

        Register tmode = currentProgram.getRegister("TMode");
        for (String[] f : funcs) {
            Address addr = toAddr(Long.parseLong(f[1], 16));
            if (mem.getBlock(addr) == null) continue;
            BigInteger v = f[2].equals("1") ? BigInteger.ONE : BigInteger.ZERO;
            try {
                currentProgram.getProgramContext().setValue(tmode, addr, addr, v);
            } catch (Exception e) {
                println("TMode conflict at " + addr + ": " + e.getMessage());
            }
        }
        int nf = 0, nl = 0;
        for (String[] f : funcs) {
            Address addr = toAddr(Long.parseLong(f[1], 16));
            if (mem.getBlock(addr) == null) continue;
            new ArmDisassembleCommand(addr, null, f[2].equals("1")).applyTo(currentProgram, monitor);
            Function fn = getFunctionAt(addr);
            if (fn == null) fn = createFunction(addr, f[0]);
            if (fn != null) {
                fn.setName(f[0], SourceType.IMPORTED);
                nf++;
            }
        }
        for (String[] l : labels) {
            Address addr = toAddr(Long.parseLong(l[1], 16));
            if (mem.getBlock(addr) == null) continue;
            createLabel(addr, l[0], true, SourceType.IMPORTED);
            nl++;
        }
        println("DsdSetup: " + nf + " of " + funcs.size() + " functions, " + nl + " data labels");
    }

    void addFileBlock(Memory mem, String name, long base, Path file) throws Exception {
        if (!Files.exists(file)) return;
        try (InputStream in = Files.newInputStream(file)) {
            mem.createInitializedBlock(name, toAddr(base), in, Files.size(file), monitor, false);
        }
    }
}
