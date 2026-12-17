#include <Python.h>
#include "library.h"

static PyMethodDef methods[] = {
    {"hello", hello, METH_NOARGS,
        "hello($module, /)\n"
        "--\n"
        "\n"
        "Return a greeting."
    },
    {"multiply", multiply, METH_VARARGS, "Multipy two numbers."},

    {"initNgspice", initNgspice, METH_NOARGS, "Initialize ngspice."},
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