#include <stdio.h>
#include <math.h>
#include <windows.h>

int main() {
    SetConsoleOutputCP(CP_UTF8);
    double a;  // 要开方的数
    double x0, x1;  // 迭代变量
    
    printf("请输入一个正数：");
    
    scanf("%lf", &a);
    
    if (a < 0) {
        printf("错误：不能对负数开平方！\n");
        return 1;
    }
    
    if (a == 0) {
        printf("√0 = 0\n");
        return 0;
    }
    
    // 初始猜测值，取a/2
    x0 = a / 2.0;
    
    // 使用迭代公式：x_(n+1) = 1/2 * (x_n + a/x_n)
    do {
        x1 = (x0 + a / x0) / 2.0;
        
        // 如果两次迭代结果的差小于10^-5，则停止迭代
        if (fabs(x1 - x0) < 1e-5) {
            break;
        }
        
        x0 = x1;  // 更新x0为当前迭代结果
    } while (1);  // 无限循环，通过break退出
    
    printf("√%.6f = %.6f\n", a, x1);
    printf("验证：%.6f² = %.6f\n", x1, x1 * x1);
    
    return 0;
}