#include <stdio.h>
#include <math.h>
#include <windows.h>

double f(double x) {
    return 2*x*x*x - 4*x*x + 3*x - 6;
}

double df(double x) {
    return 6*x*x - 8*x + 3;
}

int main() {
    SetConsoleOutputCP(CP_UTF8);
    double x0 = 1.5, x1;
    double tolerance = 1e-5;
    
    do {
        x1 = x0 - f(x0) / df(x0);
        if (fabs(x1 - x0) < tolerance) break;
        x0 = x1;
    } while (1);
    
    printf("方程 2x³-4x²+3x-6=0 的根为: %.6f\n", x1);
    printf("验证: f(%.6f) = %.6f\n", x1, f(x1));
    
    return 0;
}