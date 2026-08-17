#include <stdio.h>
#include <windows.h>

int main() {
    SetConsoleOutputCP(CP_UTF8);
    double sum = 0.0;
    double a = 2.0;  // 分子
    double b = 1.0;  // 分母
    
    printf("数列前20项：\n");
    
    for (int i = 1; i <= 20; i++) {
        double term = a / b;
        sum += term;
        
        // 输出当前项
        printf("%.0f/%.0f", a, b);
        if (i < 20) {
            printf(", ");
        } else {
            printf("\n");
        }
        
        // 更新分子和分母（斐波那契数列性质）
        double next_a = a + b;
        b = a;
        a = next_a;
    }
    
    printf("\n前20项之和 = %.10f\n", sum);
    
    return 0;
}