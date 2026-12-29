import ngpy as ng

print("initngSpice from Python")
print("============================")
ng.initialize()
print("\n")

netlist = """Voltage Divider Test
V1 1 GND 5 AC=1
R1 1 VOUT 1k
*R2 VOUT GND 4k
C1 VOUT GND 1u IC=0

.END"""

print("load netlist from Python")
print("============================")
ng.spice_command("set ngbehavior=ps")
ng.load_netlist(netlist)
print("\n")

print("send command from python")
print("============================")
ng.ac(fstart=10.0, fstop=100000.0, spacing="dec", steps=5)

print("\nAC signal names from C")
print("============================")
ng.print_signal_names()

print("\ntran signal names from C")
print("============================")
ng.tran(tstop=0.01, division=0.0001, uic=True)
ng.print_signal_names()