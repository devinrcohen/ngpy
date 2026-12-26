#include <Python.h>
#include "library.h"

atomic_bool a_initialized = false;
atomic_bool a_bgThreadRunning = false;

static PyMethodDef methods[] = {
    {"hello", hello, METH_NOARGS,
        "hello($module, /)\n"
        "--\n"
        "\n"
        "Return a greeting."
    },
    {"multiply", multiply, METH_VARARGS, "Multipy two numbers."},
    {"initngSpice", initngSpice, METH_NOARGS, "Initialize ngspice."},
    {"ngSpiceCirc", ngSpiceCirc, METH_NOARGS, "Test circuit embedded in library."},
    {"testrun", testrun, METH_NOARGS, "Run Test DC"},
    {"print_from_c", print_from_c, METH_VARARGS, "Print string passed from Python."},
    {"load_netlist", load_netlist, METH_VARARGS, "Load netlist into ngSpice."},
    {"command", command, METH_VARARGS, "Send command to ngSpice"},
    {NULL, NULL, 0, NULL} /* Sentinel */
};

static struct PyModuleDef module = {
    PyModuleDef_HEAD_INIT,
    .m_name = "ngpy",
    .m_doc = "My first native Python module",
    .m_size = -1,
    .m_methods = methods
};

PyMODINIT_FUNC PyInit_ngpy(void)
{
    return PyModule_Create(&module);
}