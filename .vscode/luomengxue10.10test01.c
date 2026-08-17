#include <stdio.h>

// 函数：计算最大公约数（GCD，使用for循环）
int gcd(int m, int n) {
    int temp;
    for (; n != 0; ) {  // 当n不为0时循环
        temp = m % n;
        m = n;
        n = temp;
    }
    return m;
}

// 函数：计算最小公倍数（LCM，使用for循环和GCD）
int lcm(int m, int n) {
    return (m * n) / gcd(m, n);
}

int main() {
    int m, n;

    // 输入两个正整数
    //printf("请输入第一个正整数: ");
    scanf("%d", &m);
    //printf("请输入第二个正整数: ");
    scanf("%d", &n);

    int gcd_result = gcd(m, n);
    int lcm_result = lcm(m, n);

    printf(" %d\n", gcd_result);
    printf(" %d\n", lcm_result);
    return 0;
}