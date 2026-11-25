// DecompileAt.java — vuelca el pseudocódigo de una función en analyzeHeadless.
// Uso: -postScript DecompileAt.java <dirección-hex>
import ghidra.app.decompiler.DecompInterface;
import ghidra.app.decompiler.DecompileResults;
import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.Address;
import ghidra.program.model.listing.Function;

public class DecompileAt extends GhidraScript {
  @Override
  public void run() throws Exception {
    String[] args = getScriptArgs();
    if (args.length < 1) {
      println("falta la dirección");
      return;
    }
    Address addr = currentProgram.getAddressFactory().getDefaultAddressSpace().getAddress(args[0]);
    Function fn = currentProgram.getFunctionManager().getFunctionAt(addr);
    if (fn == null) {
      println("sin función en " + addr);
      return;
    }
    DecompInterface decomp = new DecompInterface();
    decomp.openProgram(currentProgram);
    DecompileResults res = decomp.decompileFunction(fn, 120, monitor);
    if (!res.decompileCompleted()) {
      println("fallo de descompilación: " + res.getErrorMessage());
      return;
    }
    println(res.getDecompiledFunction().getC());
  }
}
