#ifndef INTERPOLATION_H
#define INTERPOLATION_H

// Интерполяция Лагранжа
double lagrange_interpolation(double x, const double *xs, const double *ys, int n);

// Интерполяция Ньютона
double newton_interpolation(double x, const double *xs, const double *ys, int n);

// Генерация узлов Чебышёва на [a, b]
void chebyshev_nodes(double a, double b, int n, double *nodes);

// Интерполяция с использованием узлов Чебышёва (через Лагранжа)
double chebyshev_interpolation(double x, double a, double b, const double *ys, int n);

// Эрмитова интерполяция: значения функции и производной в n узлах
double hermite_interpolation(double x, const double *xs, const double *ys, const double *dys, int n);

// Билинейная интерполяция на сетке x_values[0..nx-1], y_values[0..ny-1], z[nx*ny]
double bilinear_interpolation(double x, double y, const double *x_vals, const double *y_vals, const double *z, int nx, int ny);

#endif