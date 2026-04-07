#include "interpolation.h"

double bilinear_interpolation(double x, double y, const double *x_vals, const double *y_vals, const double *z, int nx, int ny) {
    int ix = 0;
    while (ix < nx-1 && x > x_vals[ix+1]) ix++;
    int iy = 0;
    while (iy < ny-1 && y > y_vals[iy+1]) iy++;
    if (ix >= nx-1) ix = nx-2;
    if (iy >= ny-1) iy = ny-2;
    if (ix < 0) ix = 0;
    if (iy < 0) iy = 0;
    
    double x1 = x_vals[ix], x2 = x_vals[ix+1];
    double y1 = y_vals[iy], y2 = y_vals[iy+1];
    double z11 = z[iy * nx + ix];
    double z12 = z[(iy+1) * nx + ix];
    double z21 = z[iy * nx + (ix+1)];
    double z22 = z[(iy+1) * nx + (ix+1)];
    
    double t = (x - x1) / (x2 - x1);
    double u = (y - y1) / (y2 - y1);
    return (1-t)*(1-u)*z11 + t*(1-u)*z21 + (1-t)*u*z12 + t*u*z22;
}