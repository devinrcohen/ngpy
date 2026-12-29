#ifndef PYTEST_LIBRARY_H
#define PYTEST_LIBRARY_H

#define DEBUG_SEND_CHAR
#define DEBUG_SEND_STAT
#define DEBUG_CONTROLLED_EXIT
#define DEBUG_SEND_DATA
#define DEBUG_SEND_INIT_DATA
#define DEBUG_BG_THREAD_RUNNING

#define PRINT_AND_DESTROY

#include <Python.h>
//#include <numpy/arrayobject.h>

#include <stdlib.h>
#include <string.h>

/* sharedspice.h contains the use of a bool typedef, but
 * does not include stdbool.h itself, so we provide it here
 */
#include <stdbool.h>
#include <ngspice/sharedspice.h>
#include <stdatomic.h>
#include <threads.h>
#include <stdio.h>

typedef struct NG_StringVector {
    char** list;
    size_t size;
} NG_StringVector;

NG_StringVector NG_StringVectorFromString(const char*, const char);
NG_StringVector NG_StringVectorFromList(char**);
void NG_DestroyStringVectorList(NG_StringVector*);

extern atomic_bool a_initialized;
extern atomic_bool a_bgThreadRunning;
extern NG_StringVector SignalNames;
extern NG_StringVector ParamNames;
extern NG_StringVector Netlist;

PyObject *hello(PyObject *, PyObject *);
PyObject *multiply(PyObject *, PyObject *);
PyObject *initngSpice(PyObject *, PyObject *);
PyObject *ngSpiceCirc(PyObject *, PyObject *);
PyObject *testrun(PyObject *, PyObject *);
PyObject *print_from_c(PyObject*, PyObject*);
PyObject *load_netlist(PyObject*, PyObject*);
PyObject *spice_command(PyObject*, PyObject*);
PyObject *print_signal_names(PyObject*, PyObject*);

extern int sendChar(char* msg, int ident, void* userData);
extern int sendStat(char* msg, int ident, void* userData);
extern int controlledExit(int status, bool immediate, bool quitexit, int ident, void* userData);
extern int sendData(pvecvaluesall vec, int numstructs, int ident, void* userData);
extern int sendInitData(pvecinfoall info, int ident, void* userData);
extern int bgThreadRunning(bool running, int ident, void* userData);

float db(vecvalues *vals);
float mag(double, double);
float phase_deg(vecvalues *vals);

#endif // PYTEST_LIBRARY_H