#include <stdio.h>

int main() {
    int day;
    int peaches = 1; // 第10天早上只剩下1个桃子
    
    //printf("猴子吃桃问题求解：\n");
    
    // 从第9天倒推到第1天
    for(day = 9; day >= 1; day--) {
        // 计算前一天的桃子数量
        peaches = (peaches + 1) * 2;
        printf("%dDAYMORNING: %d\n", day, peaches);
    }
    
    printf("%d\n", peaches);
    
    return 0;
}