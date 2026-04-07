#include "interpolation.h"
#include <stdlib.h>

double lagrange_interpolation(double x, const double *xs, const double *ys, int n) {
    double result = 0.0;
    for (int i = 0; i < n; i++) {
        double term = ys[i];
        for (int j = 0; j < n; j++) {
            if (j != i) {
                term *= (x - xs[j]) / (xs[i] - xs[j]);
            }
        }
        result += term;
    }
    return result;
}

double newton_interpolation(double x, const double *xs, const double *ys, int n) {
    double **table = (double**)malloc(n * sizeof(double*));
    for (int i = 0; i < n; i++) {
        table[i] = (double*)malloc((n - i) * sizeof(double));
        table[i][0] = ys[i];
    }
    for (int j = 1; j < n; j++) {
        for (int i = 0; i < n - j; i++) {
            table[i][j] = (table[i+1][j-1] - table[i][j-1]) / (xs[i+j] - xs[i]);
        }
    }
    double result = table[0][0];
    double product = 1.0;
    for (int i = 1; i < n; i++) {
        product *= (x - xs[i-1]);
        result += table[0][i] * product;
    }
    for (int i = 0; i < n; i++) free(table[i]);
    free(table);
    return result;
}