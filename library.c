#include <Python.h>
#include "library.h"
#include "utils.h"

atomic_bool a_initialized = false;
atomic_bool a_bgThreadRunning = false;
NG_StringVector SignalNames;
NG_StringVector ParamNames;
NG_StringVector Netlist;

NG_StringVector NG_StringVectorFromString(const char* strin, const char delim) {
    char **tempList = split(strin, delim);
    return (NG_StringVector) {tempList, listLength(tempList)};
}

NG_StringVector NG_StringVectorFromList(char** list) {
    size_t size = listLength(list);
    return (NG_StringVector) {list, size};
}

void NG_DestroyStringVectorList(NG_StringVector* vec) {
    if (vec == NULL) return;
    freeList(vec->list);
    vec->list = NULL;
    vec->size = 0;
}

PyObject *hello(PyObject *self, PyObject *args)
{
    return PyUnicode_FromString("Hello from C!");
}

PyObject *multiply(PyObject *self, PyObject *args) {
    double a, b;

    // parse the arguments into variables a and b
    if (!PyArg_ParseTuple(args, "dd", &a, &b))
        return NULL; // parse failed, return null

    return PyFloat_FromDouble(a * b);
}

PyObject *initngSpice(PyObject *self, PyObject *args) {
    int status = ngSpice_Init(sendChar,
        sendStat,
        controlledExit,
        sendData,
        sendInitData,
        bgThreadRunning, NULL);
    if (status != 0) {
        PyErr_Format(
            PyExc_RuntimeError,
            "ngspice initialization failed with status %d",
            status
        );
        return NULL;
    }
    a_initialized = true;
    // return python's None
    Py_RETURN_NONE;
}

PyObject *ngSpiceCirc(PyObject *self, PyObject *args) {
    char **circ = (char**)calloc(10, sizeof(char*)); // dynamically allocate string array, initialize each as NULL
    // dynamically allocate each line
    circ[0] = strdup("Voltage Divider Test");
    circ[1] = strdup("V1 1 GND 5 AC=1");
    circ[2] = strdup("R1 1 VOUT 1k");
    circ[3] = strdup("R2 VOUT GND 4k");
    circ[4] = strdup("C1 VOUT GND 10u IC=0");
    circ[5] = strdup("");
    circ[6] = strdup(".END");
    //circ[7] = NULL;

    ngSpice_Circ(circ);

    for (int i = 0; i < 10; i++)
        free(circ[i]);
    free(circ);

    Py_RETURN_NONE;
}

PyObject *testrun(PyObject *self, PyObject *args) {
    printf(".OP Test:\n");
    ngSpice_Command("op");
    printf("\n.AC Test\n");
    ngSpice_Command("ac dec 2 1 10k");
    printf("\n");
    ngSpice_Command("tran 10us 1m uic");
    printf("\n");
    Py_RETURN_NONE;
}

PyObject *print_from_c(PyObject* self, PyObject* args) {
    const char* str;

    if (!PyArg_ParseTuple(args, "s", &str))
        return NULL;
    printf("Received in C: %s\n", str);

    Py_RETURN_NONE;
}

PyObject *load_netlist(PyObject* self, PyObject* args) {
    char* netlist;
    if (!PyArg_ParseTuple(args, "s", &netlist))
        return NULL;
    printf("[netlist]\n%s\n", netlist);
    NG_StringVector circ = NG_StringVectorFromString(netlist, '\n');
    ngSpice_Circ(circ.list);
    NG_DestroyStringVectorList(&circ);
    Py_RETURN_NONE;
}

PyObject *spice_command(PyObject* self, PyObject* args) {
    char *cmd;
    if (!PyArg_ParseTuple(args, "s", &cmd))
        return NULL;
    printf("[command]\n");
    printf("%s", cmd);
    ngSpice_Command(cmd);

    Py_RETURN_NONE;
}

PyObject *print_signal_names(PyObject* self, PyObject* args) {
    // print SignalNames
    printf("\n[Printing %d vector names from vector list]\n", (int) SignalNames.size);
    for (int i = 0; SignalNames.list[i]; i++) {
        printf("%s\n", SignalNames.list[i]);
    }
#ifdef PRINT_AND_DESTROY
    NG_DestroyStringVectorList(&SignalNames);
#endif
    Py_RETURN_NONE;
}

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
    {"spice_command", spice_command, METH_VARARGS, "Send command to ngSpice"},
    {"print_signal_names", print_signal_names, METH_VARARGS, "Print signal names after simulation"},
    {NULL, NULL, 0, NULL} /* Sentinel */
};

static struct PyModuleDef module = {
    PyModuleDef_HEAD_INIT,
    .m_name = "ngpy_core",
    .m_doc = "My first native Python module",
    .m_size = -1,
    .m_methods = methods
};

PyMODINIT_FUNC PyInit_ngpy_core(void)
{
    return PyModule_Create(&module);
}