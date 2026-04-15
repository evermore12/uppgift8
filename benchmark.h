#ifndef BENCHMARK_H
#define BENCHMARK_H
typedef void (*bench_func)(void *);
typedef void (*setup_func)(void **, void*);
typedef void (*cleanup_func)(void *);
int count;
#ifdef _WIN32
#include <windows.h>
typedef LARGE_INTEGER timestamp_t;
#else
typedef struct timespec timestamp_t;
#endif
static double* results;
static timestamp_t _start, _stop;
void bench(bench_func function, setup_func setup, cleanup_func cleanup, void *config, int iterations);
long long nano_seconds();
void start_timer();
void stop_timer();
double get_min();
#endif