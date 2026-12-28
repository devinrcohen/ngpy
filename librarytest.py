import ngpy as ng
import inspect

# print(inspect.signature(ng.initNgspice))
print("initngSpice from Python")
print("============================")
ng.initngSpice()
print("\n")

# print("init ngSpiceCirc from Python")
# print("============================")
# ng.ngSpiceCirc()
# print("\n")
netlist = """Voltage Divider Test
V1 1 GND 5 AC=1
R1 1 VOUT 1k
*R2 VOUT GND 4k
C1 VOUT GND 10u IC=0

.END"""
print("load netlist from Python")
ng.load_netlist(netlist)

print("send command from python")
#ng.command("set ngbehavior=ps")
ng.spice_command("ac dec 2 .1 10000")
#ng.command("op")