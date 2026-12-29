#define _POSIX_C_SOURCE 199309L
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

static double elapsed_ms(struct timespec a, struct timespec b) {
    return (b.tv_sec - a.tv_sec) * 1000.0 + (b.tv_nsec - a.tv_nsec) / 1e6;
}

__attribute__((noinline))
long long sum_index(const int *arr, size_t n) {
    long long sum = 0;
    for (size_t i = 0; i < n; i++) sum += arr[i];
    return sum;
}

__attribute__((noinline))
long long sum_ptr(const int *arr, size_t n) {
    long long sum = 0;
    const int *p = arr;
    const int *end = arr + n;
    while (p < end) sum += *p++;
    return sum;
}

int main(void) {
    const size_t N = 50000000;
    int *arr = (int *)malloc(N * sizeof(int));
    if (!arr) { perror("malloc"); return 1; }
    srand(42);
    for (size_t i = 0; i < N; i++) arr[i] = rand() % 100;
    struct timespec t0, t1;
    clock_gettime(CLOCK_MONOTONIC, &t0);
    long long s1 = sum_index(arr, N);
    clock_gettime(CLOCK_MONOTONIC, &t1);
    double d1 = elapsed_ms(t0, t1);
    clock_gettime(CLOCK_MONOTONIC, &t0);
    long long s2 = sum_ptr(arr, N);
    clock_gettime(CLOCK_MONOTONIC, &t1);
    double d2 = elapsed_ms(t0, t1);
    printf("index   sum=%lld  time=%.3f ms\n", s1, d1);
    printf("pointer sum=%lld  time=%.3f ms\n", s2, d2);
    free(arr);
    return 0;
}
