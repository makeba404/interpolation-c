#define _USE_MATH_DEFINES
#include "interpolation.h"
#include <math.h>
#include <stdlib.h>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

void chebyshev_nodes(double a, double b, int n, double *nodes) {
    for (int k = 0; k < n; k++) {
        double t = cos((2*k+1) * M_PI / (2*n));
        nodes[k] = 0.5 * (a + b) + 0.5 * (b - a) * t;
    }
}

double chebyshev_interpolation(double x, double a, double b, const double *ys, int n) {
    double *nodes = (double*)malloc(n * sizeof(double));
    chebyshev_nodes(a, b, n, nodes);
    double result = lagrange_interpolation(x, nodes, ys, n);
    free(nodes);
    return result;
}