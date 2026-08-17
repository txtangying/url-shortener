#include <stdio.h>

int main() {
    int num, digit, sum;
    
//    printf("所有的水仙花数：\n");
    
    // 遍历所有三位数（100-999）
    for(num = 100; num <= 999; num++) {
        int temp = num;
        sum = 0;
        
        // 分解数字并计算立方和
        for(int i = 0; i < 3; i++) {
            digit = temp % 10;      // 获取最后一位数字
            sum += digit * digit * digit; // 计算立方并累加
            temp /= 10;             // 移除最后一位数字
        }
        
        // 检查是否为水仙花数
        if(sum == num) {
            printf("%d\n", num);
        }
    }
    
    return 0;
}