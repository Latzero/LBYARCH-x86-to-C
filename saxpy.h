#ifndef SAXPY_H
#define SAXPY_H

#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

/* C reference SAXPY kernel: Z[i] = A * X[i] + Y[i] */
void saxpy_c(size_t n, float a, const float *x, const float *y, float *z);

/* x86-64 assembly SAXPY kernel (Microsoft x64 ABI):
 * RCX = n, XMM1 = a, R8 = x, R9 = y, [RSP+40] = z
 */
void saxpy_asm(size_t n, float a, const float *x, const float *y, float *z);

#ifdef __cplusplus
}
#endif

#endif /* SAXPY_H */