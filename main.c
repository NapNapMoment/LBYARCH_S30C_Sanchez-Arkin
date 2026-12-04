#define _POSIX_C_SOURCE 199309L
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define MAX_RUNS 30

/**
edi = n
xmm0 = a
rsi = vector_x, rdx = vector_y
rcx = vector_z
**/
extern void vector_asm(int n, float a, float *vector_x, float *vector_y, float *vector_z);
void vector_c(int n, float a, float *vector_x, float *vector_y, float *vector_z);

static double elapsed_seconds(struct timespec start, struct timespec end) {
    return (double)(end.tv_sec - start.tv_sec) +
           (double)(end.tv_nsec - start.tv_nsec) / 1e9;
}

static void print_ten(const float *vector_z, int n){
    printf("\nFirst 10 values:");

    for (int i = 0; i < 10; i++){
        printf("\nZ[%d] = %.6f", i, vector_z[i]);
    }
}

static int check_output(int n, const float *vector_c, const float *vector_asm){
    for (int i = 0; i < n; i++){
        // if acceptable difference (< 0.0001)
        if (fabsf(vector_c[i] - vector_asm[i]) > 1e-4f) {
            printf("\nMismatch at index %d: C=%.6f, ASM=%.6f\n", i, vector_c[i], vector_asm[i]);
            return 0;
        }
    }

    return 1;
}

int main() {
    srand(7);

    // vector size n = {20^20, 20^24, 20^28}
    long sizes[] = {1L << 20, 1L << 24, 1L << 28};
    
    for (int i = 0; i < 3; i++){
        int n = (int)sizes[i];
        long size = n * (long)sizeof(float);

        // allocate memory for vectors
        float *vector_x = (float *)malloc(size);
        float *vector_y = (float *)malloc(size);
        float *vector_z_c = (float *)malloc(size);
        float *vector_z_asm = (float *)malloc(size);
        float a = 0.0f;

        // initialize a, vector_x, vector_y
        a = ((rand() % 91) + 10) / 10.0f;           // 1.0 - 10.0
        for (int j = 0; j < n; j++){
            vector_x[j] = ((float)rand() / (float)RAND_MAX) * 100.0f;
            vector_y[j] = ((float)rand() / (float)RAND_MAX) * 100.0f;
        }

        // time C
        double total_time_c = 0.0;
        for (int r = 0; r < MAX_RUNS; r++) {
            struct timespec start, end;

            clock_gettime(CLOCK_MONOTONIC, &start);
            vector_c(n, a, vector_x, vector_y, vector_z_c);
            clock_gettime(CLOCK_MONOTONIC, &end);
            total_time_c += elapsed_seconds(start, end);
        }
        double avg_time_c = total_time_c / MAX_RUNS;

        // time asm
        double total_time_asm = 0.0;
        for (int r = 0; r < MAX_RUNS; r++) {
            struct timespec start, end;
            clock_gettime(CLOCK_MONOTONIC, &start);
            vector_asm(n, a, vector_x, vector_y, vector_z_asm);
            clock_gettime(CLOCK_MONOTONIC, &end);
            total_time_asm += elapsed_seconds(start, end);
        }
        double avg_time_asm = total_time_asm / MAX_RUNS;

        // evaluation
        // print vectors
        printf("\n\nVector size n = %d\n(a = %.2f)", n, a);

        printf("\n\nC output:");
        print_ten(vector_z_c, n);

        printf("\n\nx86-64 output:");
        print_ten(vector_z_asm, n);
        
        // vector_z_c vs vector_z_asm
        int correct = check_output(n, vector_z_c, vector_z_asm);

        printf("\n\nSanity Check:");
        if (correct == 1){
            printf("\nx86-64 output matches C output");
        }
        
        printf("\nAverage C execution time (%d runs):      %.6f s", MAX_RUNS, avg_time_c);
        printf("\nAverage x86-64 execution time (%d runs): %.6f s", MAX_RUNS, avg_time_asm);

        free(vector_x);
        free(vector_y);
        free(vector_z_c);
        free(vector_z_asm);
    }
}