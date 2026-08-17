#include <stdio.h>

int main() {
    int i, j, k;
    int n = 4; // 图案的最大行宽度（星号数量）
    
    printf("输出对称三角形图案：\n\n");
    
    // 上半部分（递增）
    for(i = 1; i <= n; i++) {
        // 打印前导空格
        for(j = 1; j <= n - i; j++) {
            printf(" ");
        }
        // 打印星号
        for(k = 1; k <= 2 * i - 1; k++) {
            printf("*");
        }
        printf("\n");
    }
    
    // 下半部分（递减）
    for(i = n - 1; i >= 1; i--) {
        // 打印前导空格
        for(j = 1; j <= n - i; j++) {
            printf(" ");
        }
        // 打印星号
        for(k = 1; k <= 2 * i - 1; k++) {
            printf("*");
        }
        printf("\n");
    }
    
    return 0;
}