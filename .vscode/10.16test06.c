#include <stdio.h>
#include <windows.h>

int main() {
    int i;
    long long factorial = 1, sum = 0;
    
    SetConsoleOutputCP(CP_UTF8);

    for (i = 1; i <= 20; i++) {
        factorial *= i;        // 利用前一个阶乘结果计算当前阶乘
        sum += factorial;      // 累加到总和中
    }
    
    printf("1!+2!+3!+...+20! = %lld\n", sum);
    
    return 0;
}