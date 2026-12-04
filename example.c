#include <stdint.h>
#include <stdio.h>
#include <math.h>

#define CPROFILER_IMPLEMENTATION
#include "cprofiler.h"

void printing_loop() {
    CPROFILE("Printing");
    for (int i = 0; i < 100000; i++) {
        printf("Here is i: %d\n", i);
    }
}

int sum_loop() {
    CPROFILE("Sum");
    int sum = 0;
    for (int i = 0; i < 1000000; i++) {
        sum += i;
    }
    return sum;
}

float sqrt_sum_loop() {
    CPROFILE("Square root sum");
    float sum = 0;
    for (int i = 0; i < 1000000; i++) {
        sum += sqrtf(i);
    }
    int ex1 = sum_loop(); (void)ex1;
    int ex2 = sum_loop(); (void)ex2;

    return sum;
}

int main(void) {
    cprofiler_init(20000);

    int running = 3;

    while (running) {
        CPROFILER_FRAME_START();

        CPROFILE("While Loop");
        printing_loop();
        float ex2 = sqrt_sum_loop(); (void)ex2;
        int   ex1 = sum_loop();      (void)ex1;
 
        CProfilerNode* tree = cprofiler_get_call_tree();
        if (tree) {
            char* str = cprofiler_get_call_tree_str(tree);
            if (str) {
                printf("%s", str);
            }
        }

        running--;
    }
    
    //cprofiler_arena_free(arena);
    return 0;
}
