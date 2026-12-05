#define _CRT_SECURE_NO_WARNINGS
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <windows.h>

#include "saxpy.h"

#define BENCH_RUNS 30

static double elapsed_ms(LARGE_INTEGER start, LARGE_INTEGER end, LARGE_INTEGER freq) {
    return (double)(end.QuadPart - start.QuadPart) * 1000.0 / (double)freq.QuadPart;
}

static void print_first_ten(const char *label, const float *z, size_t n) {
    size_t limit = n < 10 ? n : 10;
    printf("%s (first %zu elements): ", label, limit);
    for (size_t i = 0; i < limit; ++i) {
        printf("%.4f%s", z[i], (i + 1 < limit) ? ", " : "\n");
    }
}

static int verify_against_c(const float *ref, const float *actual, size_t n, float tol, size_t *first_mismatch) {
    for (size_t i = 0; i < n; ++i) {
        float diff = fabsf(ref[i] - actual[i]);
        if (isnan(ref[i]) || isnan(actual[i]) || diff > tol) {
            if (first_mismatch) {
                *first_mismatch = i;
            }
            return 0;
        }
    }
    return 1;
}

static void run_example_smoke_test(void) {
    printf("=== Example Smoke Test (n = 3, A = 2.0) ===\n");
    const size_t n = 3;
    const float a = 2.0f;
    float x[3] = {1.0f, 2.0f, 3.0f};
    float y[3] = {11.0f, 12.0f, 13.0f};
    float z_c[3] = {0.0f};
    float z_asm[3] = {0.0f};

    const float expected[3] = {13.0f, 16.0f, 19.0f};
    size_t c_mismatch = 0;

    saxpy_c(n, a, x, y, z_c);
    print_first_ten("C output", z_c, n);
    if (verify_against_c(expected, z_c, n, 1e-5f, &c_mismatch)) {
        printf("Correctness check (C): output matches expected values.\n");
    } else {
        printf("Correctness check (C) FAILED at index %zu (expected=%.6f, actual=%.6f).\n",
               c_mismatch, expected[c_mismatch], z_c[c_mismatch]);
    }

    /* Uncomment once saxpy_asm is added to the project:
    saxpy_asm(n, a, x, y, z_asm);
    print_first_ten("x86-64 output", z_asm, n);
    size_t idx = 0;
    if (verify_against_c(z_c, z_asm, n, 1e-5f, &idx)) {
        printf("Correctness check: x86-64 kernel output matches C reference.\n");
    } else {
        printf("Correctness check FAILED at index %zu (C=%.6f, ASM=%.6f).\n", idx, z_c[idx], z_asm[idx]);
    }
    */
    (void)z_asm;
    printf("\n");
}

static int allocate_vectors(size_t n, float **x, float **y, float **z_c, float **z_asm) {
    *x = (float *)malloc(n * sizeof(float));
    *y = (float *)malloc(n * sizeof(float));
    *z_c = (float *)malloc(n * sizeof(float));
    *z_asm = (float *)malloc(n * sizeof(float));

    if (!*x || !*y || !*z_c || !*z_asm) {
        free(*x);
        free(*y);
        free(*z_c);
        free(*z_asm);
        *x = *y = *z_c = *z_asm = NULL;
        return 0;
    }
    return 1;
}

static void free_vectors(float *x, float *y, float *z_c, float *z_asm) {
    free(x);
    free(y);
    free(z_c);
    free(z_asm);
}

static void init_data(size_t n, float *a, float *x, float *y) {
    *a = 1.5f + ((float)(rand() % 100) / 100.0f);
    for (size_t i = 0; i < n; ++i) {
        x[i] = ((float)(rand() % 1000) / 50.0f) - 10.0f;
        y[i] = ((float)(rand() % 1000) / 50.0f) - 10.0f;
    }
}

static void benchmark_size(size_t n, int exp_pow2, LARGE_INTEGER freq) {
    float *x = NULL, *y = NULL, *z_c = NULL, *z_asm = NULL;
    if (!allocate_vectors(n, &x, &y, &z_c, &z_asm)) {
        printf("Skipping n = 2^%d (%zu): insufficient memory.\n\n", exp_pow2, n);
        return;
    }

    float a = 0.0f;
    init_data(n, &a, x, y);

    printf("=== Vector Size n = 2^%d (%zu elements, A = %.4f) ===\n", exp_pow2, n, a);

    double total_c_ms = 0.0;
    for (int run = 0; run < BENCH_RUNS; ++run) {
        LARGE_INTEGER t0, t1;
        QueryPerformanceCounter(&t0);
        saxpy_c(n, a, x, y, z_c);
        QueryPerformanceCounter(&t1);
        total_c_ms += elapsed_ms(t0, t1, freq);
    }
    double avg_c_ms = total_c_ms / (double)BENCH_RUNS;
    print_first_ten("C kernel Z", z_c, n);
    printf("C kernel average time over %d runs: %.6f ms\n", BENCH_RUNS, avg_c_ms);

    /* Uncomment once saxpy_asm is linked:
    double total_asm_ms = 0.0;
    for (int run = 0; run < BENCH_RUNS; ++run) {
        LARGE_INTEGER t0, t1;
        QueryPerformanceCounter(&t0);
        saxpy_asm(n, a, x, y, z_asm);
        QueryPerformanceCounter(&t1);
        total_asm_ms += elapsed_ms(t0, t1, freq);
    }
    double avg_asm_ms = total_asm_ms / (double)BENCH_RUNS;
    print_first_ten("x86-64 kernel Z", z_asm, n);
    printf("x86-64 kernel average time over %d runs: %.6f ms\n", BENCH_RUNS, avg_asm_ms);

    size_t mismatch_idx = 0;
    if (verify_against_c(z_c, z_asm, n, 1e-4f, &mismatch_idx)) {
        printf("Correctness check: x86-64 output matches C reference.\n");
    } else {
        printf("Correctness check FAILED at index %zu (C=%.6f, ASM=%.6f).\n",
               mismatch_idx, z_c[mismatch_idx], z_asm[mismatch_idx]);
    }
    */
    (void)z_asm;
    (void)verify_against_c;

    free_vectors(x, y, z_c, z_asm);
    printf("\n");
}

int main(void) {
    srand(42u);

    LARGE_INTEGER freq;
    QueryPerformanceFrequency(&freq);

    run_example_smoke_test();

    /* Target sizes: 2^20, 2^24, and 2^30 (with 2^29 / 2^28 fallback if 2^30 exceeds RAM) */
    const int exponents[] = {20, 24, 28};
    const size_t num_exponents = sizeof(exponents) / sizeof(exponents[0]);

    for (size_t i = 0; i < num_exponents; ++i) {
        int exp = exponents[i];
        size_t n = (size_t)1 << exp;
        float *tx = NULL, *ty = NULL, *tzc = NULL, *tzasm = NULL;

        if (allocate_vectors(n, &tx, &ty, &tzc, &tzasm)) {
            free_vectors(tx, ty, tzc, tzasm);
            benchmark_size(n, exp, freq);
        } else if (exp == 30) {
            /* Fallback test if 2^30 is too large for this machine */
            int fallbacks[] = {27, 26, 25};
            int succeeded = 0;
            for (size_t f = 0; f < sizeof(fallbacks) / sizeof(fallbacks[0]); ++f) {
                size_t fn = (size_t)1 << fallbacks[f];
                if (allocate_vectors(fn, &tx, &ty, &tzc, &tzasm)) {
                    free_vectors(tx, ty, tzc, tzasm);
                    benchmark_size(fn, fallbacks[f], freq);
                    succeeded = 1;
                    break;
                }
            }
            if (!succeeded) {
                printf("Could not allocate 2^30, 2^29, or 2^28.\n");
            }
        } else {
            printf("Skipping n = 2^%d (%zu): insufficient memory.\n\n", exp, n);
        }
    }

    return 0;
}