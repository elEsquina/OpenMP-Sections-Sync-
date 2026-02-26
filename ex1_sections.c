#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>
#include <omp.h>

#define N 1000000

int main(void) {
    double *A = (double *)malloc((size_t)N * sizeof(double));
    if (A == NULL) {
        printf("Memory allocation failed\n");
        return 1;
    }
    double sum = 0.0;
    double mean = 0.0;
    double stddev = 0.0;
    double max = 0.0;
    volatile int ready = 0;
    srand(0);
    for (int i = 0; i < N; i++) A[i] = (double)rand() / RAND_MAX;
    #pragma omp parallel shared(sum, mean, stddev, max, ready, A)
    {
        #pragma omp sections
        {
            #pragma omp section
            {
                double s = 0.0;
                for (int i = 0; i < N; i++) s += A[i];
                sum = s;
                mean = sum / N;
                #pragma omp flush(mean, ready)
                ready = 1;
            }
            #pragma omp section
            {
                int r = 0;
                while (!r) {
                    #pragma omp flush(ready, mean)
                    r = ready;
                }
                double s = 0.0;
                for (int i = 0; i < N; i++) {
                    double d = A[i] - mean;
                    s += d * d;
                }
                stddev = s;
            }
            #pragma omp section
            {
                double m = A[0];
                for (int i = 0; i < N; i++) {
                    if (A[i] > m) m = A[i];
                }
                max = m;
            }
        }
    }
    stddev = sqrt(stddev / N);
    printf("Sum     = %f\n", sum);
    printf("Max     = %f\n", max);
    printf("Std Dev = %f\n", stddev);
    free(A);
    return 0;
}
