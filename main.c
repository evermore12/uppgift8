#define _POSIX_C_SOURCE 200809L
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <limits.h>
#include <locale.h>
#include <math.h>
#include <sys/stat.h>
#include <time.h>
#include "benchmark.h"
typedef struct area
{
    char *name;
    int pop;
    int zip;
} area;

typedef struct node
{                      // or "cell", "entry", but "node" is very common
    area data;         // ← store by value (copy), not pointer
    struct node *next; // ← "next" is the standard name
} node;

typedef struct bucket
{               // or "chain", "list_head"
    node *head; // first node in this bucket's list
} bucket;

// The hash table / main structure
typedef struct codes
{
    area *table; // array of areas
    int size;    // mod
    int n;
} codes;
static int BUFFER = 200;
static int AREAS = 10000;
static int mod = 10000;
static codes *CODES;
static int total_steps = 0;

// bool findKey(codes *codes, int key)
// {

//     for (int i = 0; i < codes->n; i++)
//     {
//         if (codes->areas[i].zip == key)
//         {
//             return true;
//         }
//     }
//     return false;
// }
// bool binarySearch(codes *codes, int key)
// {
//     int min = 0;
//     int max = codes->n - 1;
//     int mid = codes->n / 2;
//     while (true)
//     {

//         if (key < codes->areas[mid].zip && min < mid)
//         {
//             max = mid - 1;
//         }
//         else if (key > codes->areas[mid].zip && max > mid)
//         {
//             min = mid + 1;
//         }
//         else
//         {
//             if (codes->areas[mid].zip == key)
//             {
//                 return true;
//             }
//             else
//             {
//                 return false;
//             }
//         }
//         mid = min + (max - min) / 2;
//     }
// }
codes *read_postcodes(char *file)
{
    codes *postnr = (codes *)malloc(sizeof(codes));
    bucket *buckets = calloc(mod, sizeof(bucket));
    FILE *fptr = fopen(file, "r");
    int k = 0;
    char *lineptr = malloc(sizeof(char) * BUFFER);
    size_t n = BUFFER;
    area *table = malloc(sizeof(area) * mod);

    for (int i = 0; i < mod; i++)
    {
        table[i].zip = -1;
    }
    while ((k < AREAS) && (fgets(lineptr, n, fptr) > 0))
    {
        char *copy = (char *)malloc(sizeof(char) * n);
        strcpy(copy, lineptr);
        area a;
        char *zip = strtok(copy, ",");
        int zippy = atoi(zip) * 100 + atoi(zip + 3);
        a.zip = zippy;
        a.name = strtok(NULL, ",");
        a.pop = atoi(strtok(NULL, ","));

        int index = zippy % mod;

        while (table[index].zip != -1)
        {
            index = (index + 1) % mod;
        }

        table[index] = a;
        k++;
    }
    fclose(fptr);
    postnr->table = table;
    postnr->n = k;
    return postnr;
}

typedef struct state
{
    int size;
    int *keys;
} state;
int lookup_steps(codes *codes, int key)
{
    int index = key % mod;
    int steps = 0;

    while (codes->table[index].zip != -1)
    {
        steps++;

        if (codes->table[index].zip == key)
            return steps;

        index = (index + 1) % mod;
    }

    return steps; // not found, still counts work done
}
void setup(void **statePtr, void *cfg)
{
    int *size = cfg;
    state *st = malloc(sizeof(state));
    int *keys = malloc(sizeof(int) * *size);

    keys[0] = 11115;
    keys[1] = 98499;

    st->keys = keys;
    st->size = *size;
    *statePtr = st;
}
void benchf(void *statePtr)
{
    state *st = statePtr;
    volatile int sum = 0;
    for (int i = 0; i < st->size; i++)
    {
        total_steps += lookup_steps(CODES, st->keys[i]);
    }
}
void cleanup(void *statePtr)
{
    state *st = statePtr;
    free(st->keys);
    free(st);
}
// void collisions(codes *postnr, int mod)
// {
//     int mx = 20;
//     int data[mod];
//     int cols[mx];
//     for (int i = 0; i < mod; i++)
//     {
//         data[i] = 0;
//     }
//     for (int i = 0; i < mx; i++)
//     {
//         cols[i] = 0;
//     }
//     for (int i = 0; i < postnr->n; i++)
//     {
//         int index = (postnr->areas[i].zip) % mod;
//         data[index]++;
//     }
//     int sum = 0;
//     for (int i = 0; i < mod; i++)
//     {
//         sum += data[i];
//         if (data[i] < mx)
//             cols[data[i]]++;
//     }
//     printf("%d", mod);
//     printf("&", mod);
//     for (int i = 1; i < mx; i++)
//     {
//         printf("%d & ", cols[i]);
//     }
//     printf("\\\\\n");
// }
int main()
{
    int mods[] = {10000, 15000, 20000, 30000};

    for (int i = 0; i < sizeof(mods) / sizeof(int); i++)
    {
        total_steps = 0;

        mod = mods[i];
        CODES = read_postcodes("postnummer.csv");

        bench(benchf, setup, cleanup, &mods[i], 100);

        printf("mod=%d avg_steps=%f\n",
               mod,
               (double)total_steps / (100 * 2));
    }
}