#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <stdlib.h>
#include <limits.h>
#include <locale.h>
#include <math.h>
#include <sys/stat.h>
#include <time.h>
#ifdef _WIN32
#include <windows.h>
typedef LARGE_INTEGER timestamp_t;
#else
typedef struct timespec timestamp_t;
#endif
typedef void (*bench_func)(void *);
typedef void (*setup_func)(void **, void *);
typedef void (*cleanup_func)(void *);
static int count = 0;
static double *results;
static timestamp_t _start, _stop;
void start_timer(void) {
#ifdef _WIN32
    QueryPerformanceCounter(&_start);
#else
    clock_gettime(CLOCK_MONOTONIC, &_start);
#endif
}

void stop_timer(void) {
#ifdef _WIN32
    QueryPerformanceCounter(&_stop);
#else
    clock_gettime(CLOCK_MONOTONIC, &_stop);
#endif
}

long long nano_seconds(void) {
#ifdef _WIN32
    static LARGE_INTEGER freq = {0};
    if (freq.QuadPart == 0) QueryPerformanceFrequency(&freq);
    return (_stop.QuadPart - _start.QuadPart) * 1000000000LL / freq.QuadPart;
#else
    return (_stop.tv_sec  - _start.tv_sec)  * 1000000000LL +
           (_stop.tv_nsec - _start.tv_nsec);
#endif
}
void bench(bench_func func, setup_func setup, cleanup_func cleanup, void *config, int iterations)
{
    free(results);
    results = (double*)malloc(sizeof(double) * iterations);
    count = 0;
    for (int i = 0; i < iterations; i++)
    {
        void *state = NULL;
        setup(&state, config);
        start_timer();
        func(state);
        stop_timer();
        results[i] = nano_seconds();
        cleanup(state);
        count++;
    }
}

double get_min()
{
    double min = __LDBL_MAX__;
    for (int i = 0; i < count; i++)
    {
        if(results[i] < min)
        {
            min = results[i];
        }
    }
    return min;
}


