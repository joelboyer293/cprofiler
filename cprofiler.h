#ifndef CPROFILER_H
#define CPROFILER_H

#include <stdint.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    const char* label;
    uint64_t    timestamp;
} CProfilerEvent;

typedef struct {
    CProfilerEvent* events;
    uint64_t cursor;
} CProfilerContext;

#define CPROFILER_CONCAT_(a,b) a##b
#define CPROFILER_CONCAT(a,b) CPROFILER_CONCAT_(a,b)
#define CPROFILER_INIT() cprofiler_init()
#define CPROFILE(label) \
    cprofiler_push(label); \
    const char* CPROFILER_CONCAT(cprofiler_zone_, __LINE__) __attribute__((cleanup(cprofiler_end_))) = (label)

void cprofiler_init(void);
void cprofiler_push(const char* label);

static inline void cprofiler_end_(const char** unused) {
    (void)unused; cprofiler_push("_END_");
}

#ifdef CPROFILER_IMPLEMENTATION
    static CProfilerContext cprofiler_;

    void cprofiler_init(void) {
        cprofiler_.events =  malloc(2 * 1024 * 1024); // 2 MB
        cprofiler_.cursor = 0;
    }

    void cprofiler_push(const char* label) {
        struct timespec cprofiler_ts;
        clock_gettime(CLOCK_MONOTONIC, &cprofiler_ts);
        cprofiler_.events[cprofiler_.cursor].timestamp = cprofiler_ts.tv_sec * 1000000000ull + cprofiler_ts.tv_nsec;
        cprofiler_.events[cprofiler_.cursor].label = label;
        cprofiler_.cursor++;
    }

#endif // CPROFILER_IMPLEMENTATION
#endif // CPROFILER_H