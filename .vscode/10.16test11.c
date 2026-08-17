#include <stdio.h>
#include <windows.h>

int main() {
    SetConsoleOutputCP(CP_UTF8);
    double height = 100.0;  // 初始高度100米
    double total_distance = 100.0; // 总路程，初始为第一次下落的100米
    int n = 10; // 第10次落地

    // 计算前9次反弹和下落
    for (int i = 1; i < n; i++) {
        height /= 2.0; // 反弹高度为上一次的一半
        total_distance += 2 * height; // 每次反弹和下落都要经过这个高度（两次）
    }

    // 第10次反弹高度（第10次落地后反弹的高度）
    double bounce10 = height / 2.0;

    printf("第10次落地时,球共经过 %.6f 米\n", total_distance);
    printf("第10次反弹高度为 %.6f 米\n", bounce10);

    return 0;
}