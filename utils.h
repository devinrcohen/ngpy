//
// Created by devinrcohen on 12/25/26.
//

#ifndef NGPY_UTILS_H
#define NGPY_UTILS_H

#include <string.h>
#include <stdlib.h>
#include <stdio.h>
#include <ctype.h>

char** split(const char*, char);
void freeList(char**);
char* stringToLower(char*);

#endif //NGPY_UTILS_H