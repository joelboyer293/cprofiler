#include <stdio.h>

#define CPROFILER_IMPLEMENTATION
#include "cprofiler.h"

int main(void) {

    CPROFILER_INIT();

    int running = 5;

    while (running) {
        CPROFILE("While Loop");
        for (int i = 0; i < 100000; i++) {
            printf("Here is i: %d\n", i);
        }
        running--;
    }

    for (uint64_t i = 0; i < cprofiler_.cursor; i++) {
        printf("%s : %lu\n", cprofiler_.events[i].label, cprofiler_.events[i].timestamp);
    }
}