#include <stdio.h>
#include <math.h>
#include <windows.h>

double f(double x) {
    return 2*x*x*x - 4*x*x + 3*x - 6;
}

int main() {
    SetConsoleOutputCP(CP_UTF8);
    double a = -10.0, b = 10.0, c;
    double tolerance = 1e-5;
    
    // 检查区间端点
    if (fabs(f(a)) < tolerance) {
        printf("根为: x = %.6f\n", a);
        return 0;
    }
    if (fabs(f(b)) < tolerance) {
        printf("根为: x = %.6f\n", b);
        return 0;
    }
    
    // 检查区间两端函数值是否异号
    if (f(a) * f(b) > 0) {
        printf("错误：区间两端函数值同号，无法保证有根！\n");
        return 1;
    }
    
    // 二分法迭代
    while ((b - a) > tolerance) {
        c = (a + b) / 2.0;
        
        if (fabs(f(c)) < tolerance) {
            break;
        }
        
        if (f(a) * f(c) < 0) {
            b = c;
        } else {
            a = c;
        }
    }
    
    printf("方程 2x³-4x²+3x-6=0 在区间(-10,10)的根为: %.6f\n", c);
    printf("验证: f(%.6f) = %.6f\n", c, f(c));
    
    return 0;
}