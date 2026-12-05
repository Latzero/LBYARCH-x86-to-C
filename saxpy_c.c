#include "saxpy.h"

void saxpy_c(size_t n, float a, const float *x, const float *y, float *z) {
    for (size_t i = 0; i < n; ++i) {
        z[i] = a * x[i] + y[i];
    }
}