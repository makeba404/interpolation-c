#include "interpolation.h"
#include <stdlib.h>
#include <math.h>

static int gauss_solve(int n, double **A, double *b, double *x) {
    for (int i = 0; i < n; i++) {
        int max_row = i;
        for (int k = i+1; k < n; k++) {
            if (fabs(A[k][i]) > fabs(A[max_row][i])) max_row = k;
        }
        if (fabs(A[max_row][i]) < 1e-12) return 0;
        if (max_row != i) {
            double *tmp = A[i];
            A[i] = A[max_row];
            A[max_row] = tmp;
            double t = b[i];
            b[i] = b[max_row];
            b[max_row] = t;
        }
        double diag = A[i][i];
        for (int j = i; j < n; j++) A[i][j] /= diag;
        b[i] /= diag;
        for (int k = 0; k < n; k++) {
            if (k != i) {
                double factor = A[k][i];
                for (int j = i; j < n; j++) A[k][j] -= factor * A[i][j];
                b[k] -= factor * b[i];
            }
        }
    }
    for (int i = 0; i < n; i++) x[i] = b[i];
    return 1;
}

double hermite_interpolation(double x, const double *xs, const double *ys, const double *dys, int n) {
    int m = 2 * n;
    double **A = (double**)malloc(m * sizeof(double*));
    for (int i = 0; i < m; i++) A[i] = (double*)malloc(m * sizeof(double));
    double *b = (double*)malloc(m * sizeof(double));
    
    for (int i = 0; i < n; i++) {
        double xi = xs[i];
        double pow = 1.0;
        for (int j = 0; j < m; j++) {
            A[i][j] = pow;
            pow *= xi;
        }
        b[i] = ys[i];
        
        int row = n + i;
        pow = 1.0;
        for (int j = 0; j < m; j++) {
            if (j == 0) A[row][j] = 0.0;
            else {
                A[row][j] = j * pow;
                pow *= xi;
            }
        }
        b[row] = dys[i];
    }
    
    double *coeffs = (double*)malloc(m * sizeof(double));
    int success = gauss_solve(m, A, b, coeffs);
    double result = 0.0;
    if (success) {
        double pow = 1.0;
        for (int j = 0; j < m; j++) {
            result += coeffs[j] * pow;
            pow *= x;
        }
    }
    
    for (int i = 0; i < m; i++) free(A[i]);
    free(A);
    free(b);
    free(coeffs);
    return result;
}