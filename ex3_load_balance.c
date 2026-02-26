#include <stdio.h>
#include <math.h>
#include <omp.h>

void task_light(int N) {
    double x = 0.0;
    for (int i = 0; i < N; i++) {
        x += sin(i * 0.001);
    }
    if (x == -1.0) printf("%f\n", x);
}

void task_moderate(int N) {
    double x = 0.0;
    for (int i = 0; i < 5 * N; i++) {
        x += sqrt(i * 0.5) * cos(i * 0.001);
    }
    if (x == -1.0) printf("%f\n", x);
}

void task_heavy(int N) {
    double x = 0.0;
    for (int i = 0; i < 20 * N; i++) {
        x += sqrt(i * 0.5) * cos(i * 0.001) * sin(i * 0.0001);
    }
    if (x == -1.0) printf("%f\n", x);
}

int main(int argc, char **argv) {
    int N = 100000;
    if (argc > 1) N = atoi(argv[1]);
    double start = omp_get_wtime();
    #pragma omp parallel sections
    {
        #pragma omp section
        task_light(N);
        #pragma omp section
        task_moderate(N);
        #pragma omp section
        task_heavy(N);
    }
    double end = omp_get_wtime();
    printf("Execution time = %f seconds\n", end - start);
    return 0;
}
