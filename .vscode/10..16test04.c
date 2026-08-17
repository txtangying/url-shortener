#include <stdio.h>
#include <ctype.h>
#include <windows.h>

int main() {
    char c;
    int letters = 0, spaces = 0, digits = 0, others = 0;

    SetConsoleOutputCP(CP_UTF8);

    printf("请输入一行字符：");
    while ((c = getchar()) != '\n' && c != EOF) {
        if (isalpha(c)) {
            letters++;
        } else if (isspace(c)) {
            spaces++;
        } else if (isdigit(c)) {
            digits++;
        } else {
            others++;
        }
    }

    printf("\n统计结果：\n");
    printf("英文字母：%d\n", letters);
    printf("空格：%d\n", spaces);
    printf("数字：%d\n", digits);
    printf("其他字符：%d\n", others);

    return 0;
}