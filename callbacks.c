//
// Created by devinrcohen on 12/16/26.
//

#include "library.h"

float db(vecvalues *vals) {
    return 20*log10(mag(vals->creal, vals->cimag));
}

float mag(double real, double imag) {
    return sqrt(real*real+imag*imag);
}

float phase_deg(vecvalues *vals) {
    return (180.0/Py_MATH_PI) * atan2(vals->cimag, vals->creal);
}

extern int sendChar(char* msg, int ident, void* userData) {
#ifdef DEBUG_SEND_CHAR
    printf("[SEND_CHAR]\n");
    printf("%s\n", msg);
    printf("[SEND_CHAR_END]\n");
#endif
    return 0;
}

extern int sendStat(char* msg, int ident, void* userData) {
#ifdef DEBUG_SEND_STAT
    printf("[SEND_STAT]\n");
    printf("%s\n", msg);
    printf("[SEND_STAT_END]\n\n");
#endif
    return 0;
}

extern int controlledExit(int status, bool immediate, bool quitexit, int ident, void* userData) {
#ifdef DEBUG_CONTROLLED_EXIT
    printf("[CONTROLLED_EXIT]\n");
    printf("Exited with status %d\n", status);
    printf("[CONTROLLED_EXIT_END]\n\n");
#endif
    /* Controlled Exit Logic Goes Here*/
    a_initialized = false;
    return 0;
}

extern int sendData(pvecvaluesall vec, int numstructs, int ident, void* userData) {
    const int n = vec->veccount;
#ifdef DEBUG_SEND_DATA
    printf("[SEND_DATA]\n");
    printf("veccount: %d\n"
           "number of structs: %d\n",
           n, numstructs);
#endif
    for (int i=0; i < n; ++i) {
        if (vec->vecsa[i]->is_complex && strcmp(vec->vecsa[i]->name,"frequency") && strcmp(vec->vecsa[i]->name,"time")) {
#ifdef DEBUG_SEND_DATA
            printf("%s = (%f dB, %f deg)\n",
                vec->vecsa[i]->name,
                db(vec->vecsa[i]),
                phase_deg(vec->vecsa[i]));
#endif
            /* Build Vector Logic Goes Here */

        }
#ifdef DEBUG_SEND_DATA
        else {
            char unit[3];
            if (!strcmp(vec->vecsa[i]->name, "frequency")) strcpy(unit, "Hz");
            else if (!strcmp(vec->vecsa[i]->name, "time")) strcpy(unit, "s");
            else strcpy(unit, "");
            printf("%s = %f %s\n", vec->vecsa[i]->name, vec->vecsa[i]->creal, unit);
        }
    }
    printf("[SEND_DATA_END]\n\n");
#endif
    return 0;
}

extern int sendInitData(pvecinfoall info, int ident, void* userData) {
#ifdef DEBUG_SEND_INIT_DATA
    printf("[SEND_INIT_DATA]\n");
    printf("name: %s\n"
           "title: %s\n"
           "date: %s\n"
           "type: %s\n"
           "veccount: %d\n",
           info->name,
           info->title,
           info->date,
           info->type,
           info->veccount);
    printf("vector names: ");
#endif
    for (int i=0; i<info->veccount-1; i++) {
#ifdef DEBUG_SEND_INIT_DATA
        printf("%s, ", info->vecs[i]->vecname);
#endif
        /* Populate Vector Names logic goes here*/
    }
#ifdef DEBUG_SEND_INIT_DATA
    printf("%s\n", info->vecs[info->veccount-1]->vecname);
    printf("[SEND_INIT_DATA_END]\n\n");
#endif

    return 0;
}

extern int bgThreadRunning(bool running, int ident, void* userData) {
#ifdef DEBUG_BG_THREAD_RUNNING
    printf("[BG_THREAD_RUNNING]\n");
    char *out = running ? "running" : "not running" ;
    printf("%s\n", out);
    printf("[BG_THREAD_RUNNING_END]\n\n");
#endif
    a_bgThreadRunning = true;
    return 0;
}