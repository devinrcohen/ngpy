//
// Created by devinrcohen on 12/23/26.
//

#include "utils.h"

char** split(const char* strin, char delim) {
    int numberOfTokens = 0;
    // int len = strlen(temp);
    int len = strlen(strin);
    // count all instances of delimiter
    for (int i = 0; i < len; i++) {
        if (strin[i] == delim) numberOfTokens++;
    }
    char **list = (char**) malloc((numberOfTokens+2) * sizeof(*list));

    const char *start = strin;
    const char *p = strin;
    size_t i = 0;

    while (1) {
        if (*p == delim || *p == '\0') { // found a delimiter or end of the string
            if (p > start)
                list[i++] = strndup(start, p - start); // copy number of characters between new token and delimiter
            if (*p == '\0') // end it
                break;
            start = p + 1; // start at next token
        }
        p++; // move cursor
    }
    list[i] = NULL;
    return list;
}

void freeList(char** list) {
    for (int i = 0; list[i] != NULL; i++) {
        free(list[i]);
    }
    free(list);
}

char* stringToLower(char* strin) {
    char* temp = strdup(strin);
    size_t len = strlen(strin);
    for (size_t i = 0; i < len; i++)
        temp[i] = tolower(temp[i]);
    return temp;
}