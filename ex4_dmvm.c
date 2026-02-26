#include <stdio.h>
#include <stdlib.h>
#include <omp.h>

void dmvm_v1(int n, int m, double *lhs, double *rhs, double *mat) {
    #pragma omp parallel for schedule(static)
    for (int r = 0; r < m; ++r) {
        double sum = 0.0;
        for (int c = 0; c < n; ++c) {
            sum += mat[r + c * m] * rhs[c];
        }
        lhs[r] = sum;
    }
}

void dmvm_v2(int n, int m, double *lhs, double *rhs, double *mat) {
    #pragma omp parallel
    {
        #pragma omp for schedule(dynamic) nowait
        for (int r = 0; r < m; ++r) {
            double sum = 0.0;
            for (int c = 0; c < n; ++c) {
                sum += mat[r + c * m] * rhs[c];
            }
            lhs[r] = sum;
        }
    }
}

void dmvm_v3(int n, int m, double *lhs, double *rhs, double *mat) {
    #pragma omp parallel
    {
        #pragma omp for schedule(static) nowait
        for (int r = 0; r < m; ++r) {
            double sum = 0.0;
            for (int c = 0; c < n; ++c) {
                sum += mat[r + c * m] * rhs[c];
            }
            lhs[r] = sum;
        }
    }
}

int main(int argc, char **argv) {
    int n = 40000;
    int m = 600;
    int version = 1;
    if (argc > 1) version = atoi(argv[1]);
    double *mat = (double *)malloc((size_t)n * m * sizeof(double));
    double *rhs = (double *)malloc((size_t)n * sizeof(double));
    double *lhs = (double *)malloc((size_t)m * sizeof(double));
    if (!mat || !rhs || !lhs) return 1;
    for (int c = 0; c < n; ++c) {
        rhs[c] = 1.0;
        for (int r = 0; r < m; ++r) mat[r + c * m] = 1.0;
    }
    for (int r = 0; r < m; ++r) lhs[r] = 0.0;
    double start = omp_get_wtime();
    if (version == 1) dmvm_v1(n, m, lhs, rhs, mat);
    else if (version == 2) dmvm_v2(n, m, lhs, rhs, mat);
    else dmvm_v3(n, m, lhs, rhs, mat);
    double end = omp_get_wtime();
    printf("lhs[0]=%.1f time=%f\n", lhs[0], end - start);
    free(mat);
    free(rhs);
    free(lhs);
    return 0;
}
