import ngpy_core as ngpyc
def initialize():
    ngpyc.initngSpice()

def spice_command(cmd: str):
    if str == "":
        return None
    return ngpyc.spice_command(cmd)
def load_netlist(netlist: str):
    if str == "":
        return None
    return ngpyc.load_netlist(netlist)

def op():
    ngpyc.spice_command("op")

def ac(fstart=10.0, fstop=100000.0, spacing="dec", steps=50):
    if not spacing=="dec" or spacing == "oct" or spacing == "lin":
        return None
    return ngpyc.spice_command(f"ac {spacing} {steps} {fstart} {fstop}")

def tran(division=0.000010, tstop=0.001, uic=False):
    cmd = f"tran {division} {tstop} "
    if uic: cmd = cmd + "uic"
    print(f"uic: {uic}")
    #return ngpyc.spice_command(f"tran {division} {tstop}")
    return ngpyc.spice_command(cmd)

def print_signal_names():
    ngpyc.print_signal_names()