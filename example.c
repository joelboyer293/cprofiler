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
    cprofiler_create(20000);

    CProfilerArena* my_arena = cprofiler_arena_alloc(1024*1024);
    char* out_str = (char*)(my_arena) + my_arena->pos;
    uint64_t frame_cnt = 0;

    int running = 5;

    while (running) {
        CPROFILER_FRAME_START();

        CPROFILE("While Loop");
        printing_loop();
        float ex2 = sqrt_sum_loop(); (void)ex2;
        int   ex1 = sum_loop();      (void)ex1;
 
        CProfilerNode* tree = cprofiler_get_call_tree(NULL);
        if (tree) {
            char* s = cprofiler_get_call_tree_str(my_arena, tree); (void)s;
            frame_cnt++;
        }

        running--;
    }

    printf("\n--- My arena ---\n");
    for (uint64_t i = 0; i < frame_cnt; i++) {
        int len = 1 + printf("%s", out_str);
        out_str += len;
    }

    free(my_arena);
    cprofiler_destroy();
    return 0;
}
