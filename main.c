//
// Created by devinrcohen on 12/25/26.
//

#include <stdio.h>
#include "utils.h"

int main (int argc, char** argv) {
    printf("hello, from executable\n");
    char *netlist = "Hello\nthere princess\nhow are you?";
    //printf("%s\n", netlist);
    char **list = split(netlist, '\n');
    for (int i=0; list[i] != NULL; i++) {
        printf("%s#\n",list[i]);
    }
    freeList(list);
    return 0;
}