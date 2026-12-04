void vector_c(int n, float a, float *X, float *Y, float *Z) {
    for (int i = 0; i < n; i++) {
        Z[i] = a * X[i] + Y[i];
    }
}