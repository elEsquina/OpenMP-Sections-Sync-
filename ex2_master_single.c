#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <omp.h>

#define N 1000

void init_matrix(int n, double *A) {
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            A[i * n + j] = (double)(i + j);
        }
    }
}

void print_matrix(int n, double *A) {
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            printf("%6.1f ", A[i * n + j]);
        }
        printf("\n");
    }
}

int main(void) {
    double *A = (double *)malloc((size_t)N * N * sizeof(double));
    if (!A) {
        printf("Memory allocation failed\n");
        return 1;
    }
    double sum = 0.0;
    double start = omp_get_wtime();
    #pragma omp parallel
    {
        #pragma omp master
        init_matrix(N, A);
        #pragma omp barrier
        #pragma omp single
        {
            if (N <= 10) print_matrix(N, A);
        }
        #pragma omp for reduction(+:sum)
        for (int i = 0; i < N * N; i++) sum += A[i];
    }
    double end = omp_get_wtime();
    printf("Sum = %lf\n", sum);
    printf("Execution time = %lf seconds\n", end - start);
    free(A);
    return 0;
}
