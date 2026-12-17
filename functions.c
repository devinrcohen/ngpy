//
// Created by devinrcohen on 12/16/26.
//

#include "library.h"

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

PyObject *initNgspice(PyObject *self, PyObject *args) {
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

    // return python's None
    Py_RETURN_NONE;
}