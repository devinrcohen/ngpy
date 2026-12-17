//
// Created by devinrcohen on 12/16/26.
//

#include "library.h"

extern int sendChar(char* msg, int ident, void* userData) {
    printf("sendChar: %s\n", msg);
    return 0;
}

extern int sendStat(char* msg, int ident, void* userData) {
    printf("sendStat: %s\n", msg);
    return 0;
}

extern int controlledExit(int status, bool immediate, bool quitexit, int ident, void* userData) {
    printf("Exited with status %d\n", status);
    return 0;
}

extern int sendData(pvecvaluesall vec, int numstucts, int ident, void* userData) {
    const int n = vec->veccount;
    printf("veccount; %d\n"
           "number of structs: %d\n"
           , n, numstucts);
    for (int i=0; i < n; ++i) {
        printf("Re: %f, Im: %f\n",
            vec->vecsa[i]->creal,
            vec->vecsa[i]->cimag);
    }
    return 0;
}

extern int sendInitData(pvecinfoall info, int ident, void* userData) {
    printf("name: %s\n"
           "title: %s\n"
           "date: %s\n"
           "type: %s\n"
           "veccount: %d\n"
           "vector names:\n",
           info->name,
           info->title,
           info->date,
           info->type,
           info->veccount);
    return 0;
}

extern int bgThreadRunning(bool running, int ident, void* userData) {
    char *out = running ? "running" : "not running" ;
    printf("%s\n\n", out);
    return 0;
}