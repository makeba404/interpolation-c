#include <stdio.h>
#include <math.h>
#include "interpolation.h"

double f(double x) { return sin(x); }
double df(double x) { return cos(x); }

int main() {
    printf("==================================================\n");
    printf("   Демонстрация методов интерполяции на C\n");
    printf("==================================================\n\n");

    // 1. Интерполяция Лагранжа и Ньютона
    printf("1. Интерполяция Лагранжа и Ньютона\n");
    int n = 5;
    double xs[] = {0.0, 0.5, 1.0, 1.5, 2.0};
    double ys[] = {f(xs[0]), f(xs[1]), f(xs[2]), f(xs[3]), f(xs[4])};
    double x_test = 1.2;
    double exact = f(x_test);
    double lag = lagrange_interpolation(x_test, xs, ys, n);
    double newt = newton_interpolation(x_test, xs, ys, n);
    printf("   f(x) = sin(x)\n");
    printf("   Узлы: 0.0, 0.5, 1.0, 1.5, 2.0\n");
    printf("   x = %.2f\n", x_test);
    printf("   Точное значение:   %f\n", exact);
    printf("   Лагранж:           %f  (ошибка: %e)\n", lag, fabs(lag - exact));
    printf("   Ньютон:            %f  (ошибка: %e)\n\n", newt, fabs(newt - exact));

    // 2. Интерполяция с узлами Чебышёва
    printf("2. Интерполяция с узлами Чебышёва\n");
    double a = 0.0, b = 2.0;
    int n_cheb = 5;
    double *ys_cheb = (double*)malloc(n_cheb * sizeof(double));
    double *cheb_nodes = (double*)malloc(n_cheb * sizeof(double));
    chebyshev_nodes(a, b, n_cheb, cheb_nodes);
    for (int i = 0; i < n_cheb; i++) {
        ys_cheb[i] = f(cheb_nodes[i]);
    }
    double cheb_val = chebyshev_interpolation(x_test, a, b, ys_cheb, n_cheb);
    printf("   f(x) = sin(x) на [0,2]\n");
    printf("   Узлы Чебышёва: ");
    for (int i = 0; i < n_cheb; i++) printf("%.3f ", cheb_nodes[i]);
    printf("\n   x = %.2f\n", x_test);
    printf("   Точное значение:   %f\n", exact);
    printf("   Чебышёв (Лагранж): %f  (ошибка: %e)\n\n", cheb_val, fabs(cheb_val - exact));
    free(ys_cheb);
    free(cheb_nodes);

    // 3. Эрмитова интерполяция
    printf("3. Эрмитова интерполяция (с производными)\n");
    int n_herm = 2;
    double xs_herm[] = {0.0, 1.0};
    double ys_herm[] = {f(0.0), f(1.0)};
    double dys_herm[] = {df(0.0), df(1.0)};
    double x_herm = 0.5;
    double exact_herm = f(x_herm);
    double herm_val = hermite_interpolation(x_herm, xs_herm, ys_herm, dys_herm, n_herm);
    printf("   f(x) = sin(x), f'(x) = cos(x)\n");
    printf("   Узлы: x=0 и x=1\n");
    printf("   x = %.2f\n", x_herm);
    printf("   Точное значение:   %f\n", exact_herm);
    printf("   Эрмит:             %f  (ошибка: %e)\n\n", herm_val, fabs(herm_val - exact_herm));

    // 4. Билинейная интерполяция (многомерная)
    printf("4. Билинейная интерполяция (2D)\n");
    int nx = 3, ny = 3;
    double x_vals[] = {0.0, 1.0, 2.0};
    double y_vals[] = {0.0, 1.0, 2.0};
    // Функция z = x + y
    double z[] = {
        0.0, 1.0, 2.0,   // y=0
        1.0, 2.0, 3.0,   // y=1
        2.0, 3.0, 4.0    // y=2
    };
    double xq = 0.5, yq = 0.5;
    double exact_bilin = xq + yq;
    double bilinear_val = bilinear_interpolation(xq, yq, x_vals, y_vals, z, nx, ny);
    printf("   Исходная функция: z(x,y) = x + y\n");
    printf("   Сетка: x = {0,1,2}, y = {0,1,2}\n");
    printf("   Точка: (%.1f, %.1f)\n", xq, yq);
    printf("   Точное значение:   %f\n", exact_bilin);
    printf("   Билинейная:        %f  (ошибка: %e)\n\n", bilinear_val, fabs(bilinear_val - exact_bilin));

    printf("==================================================\n");
    printf("   Все вычисления выполнены.\n");
    printf("==================================================\n");
    return 0;
}