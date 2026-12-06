# SAXPY Kernel Benchmark: C vs. x86-64

This project implements and benchmarks the **SAXPY** kernel (`Z[i] = A * X[i] + Y[i]`) in both **C** and **x86-64 assembly (MASM)** using scalar SIMD floating-point instructions (`movss`, `mulss`, `addss`) under the Microsoft x64 calling convention. A C driver (`main.c`) benchmarks each kernel over **30 iterations** (timing only the kernel execution), prints the first 10 elements of `Z`, and verifies x86-64 outputs against the C reference.

## Performance Results (30-Run Averages)

| Vector Size ($n$) | Elements | Scalar `A` | C Avg Time (ms) | x86-64 MASM Avg Time (ms) | Speedup (C / x86-64) |
| :--- | :--- | :--- | :--- | :--- | :--- |
| $2^{20}$ | 1,048,576 | 2.2500 | 1.867300 ms | 0.471227 ms | ~3.96x |
| $2^{24}$ | 16,777,216 | 1.5000 | 27.498583 ms | 10.539220 ms | ~2.61x |
| $2^{28}$ | 268,435,456 | 1.8700 | 444.983093 ms | 176.855337 ms | ~2.52x |

### Performance Analysis
- **Scaling behavior:** Runtime scales roughly linearly with vector length $n$ as data volume grows from ~12 MB ($2^{20}$) to ~192 MB ($2^{24}$) and ~3.0 GB ($2^{28}$) across `X`, `Y`, and `Z`.
- **Memory bandwidth impact:** Because SAXPY does minimal arithmetic (`1 mul + 1 add` per element) per 12 bytes of array traffic (`X`, `Y`, `Z`), larger arrays are primarily limited by DRAM bandwidth.
- **C vs. x86-64:** The scalar x86-64 MASM kernel consistently outperforms the C kernel while matching C outputs across all test sizes.
- **Size ceiling ($2^{28}$):** Tested up to $2^{28}$ elements as a practical memory ceiling on this machine rather than $2^{30}$ (~12 GB across three `float` arrays).

## Screenshots

### C Output & Baseline Check
![C Output and Correctness Check](screenshots/c-output.png)

### x86-64 MASM Output & Correctness Check Using C Output
![x86-64 Output and Correctness Check](screenshots/x86-64-output.png)

## Walkthrough Video
[Watch the video here](https://www.youtube.com/watch?v=bDoVX7rcPJA)
