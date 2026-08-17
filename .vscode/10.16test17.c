#include <stdio.h>
#include <windows.h>

int main() {
    SetConsoleOutputCP(CP_UTF8);
    char a, b, c;
    
    // 直接遍历可能的配对
    for (a = 'X'; a <= 'Z'; a++) {
        if (a == 'X') continue;  // A不和X比
        
        for (b = 'X'; b <= 'Z'; b++) {
            if (b == a) continue;  // B的对手不能和A相同
            
            c = 'X' + 'Y' + 'Z' - a - b;  // 计算C的对手
            
            if (c != 'X' && c != 'Z') {  // C不和X、Z比
                printf("比赛配对名单：\n");
                printf("A 的对手是 %c\n", a);
                printf("B 的对手是 %c\n", b);
                printf("C 的对手是 %c\n", c);
                return 0;
            }
        }
    }
    
    printf("未找到符合条件的配对！\n");
    return 0;
}