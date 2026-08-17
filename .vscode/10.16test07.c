#include <stdio.h>
#include <windows.h>

int main() {

    SetConsoleOutputCP(CP_UTF8);
    // 计算 ∑k=1^100 k
    int sum1 = 0;
    for (int k = 1; k <= 100; k++) {
        sum1 += k;
    }
    
    // 计算 ∑k=1^50 k²
    int sum2 = 0;
    for (int k = 1; k <= 50; k++) {
        sum2 += k * k;
    }
    
    // 计算 ∑k=1^10 1/k
    double sum3 = 0.0;
    for (int k = 1; k <= 10; k++) {
        sum3 += 1.0 / k;  // 使用1.0确保浮点数除法
    }
    
    // 计算三个和的总和
    double total = sum1 + sum2 + sum3;
    
    // 输出结果
    printf("∑k=1^100 k = %d\n", sum1);
    printf("∑k=1^50 k² = %d\n", sum2);
    printf("∑k=1^10 1/k = %.6f\n", sum3);
    printf("总和 = %.6f\n", total);
    
    return 0;
}