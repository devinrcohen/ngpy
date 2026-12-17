#ifndef PYTEST_LIBRARY_H
#define PYTEST_LIBRARY_H

#include <Python.h>
#include <stdio.h>
/* sharedspice.h contains the use of a bool typedef, but
 * does not include stdbool.h itself, so we provide it here
 */
#include <stdbool.h>
#include <ngspice/sharedspice.h>

PyObject *hello(PyObject *, PyObject *);
PyObject *multiply(PyObject *, PyObject *);
PyObject *initNgspice(PyObject *, PyObject *);

extern int sendChar(char* msg, int ident, void* userData);
extern int sendStat(char* msg, int ident, void* userData);
extern int controlledExit(int status, bool immediate, bool quitexit, int ident, void* userData);
extern int sendData(pvecvaluesall vec, int numstucts, int ident, void* userData);
extern int sendInitData(pvecinfoall info, int ident, void* userData);
extern int bgThreadRunning(bool running, int ident, void* userData);

#endif // PYTEST_LIBRARY_H