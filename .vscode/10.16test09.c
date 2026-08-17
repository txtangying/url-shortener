#include <stdio.h>
#include <windows.h>

int main() {
    SetConsoleOutputCP(CP_UTF8);
    int i, j, sum;
    
    printf("1000以内的完数有:\n");
    
    for (i = 2; i <= 1000; i++) {
        sum = 0;
        
        // 优化：只需遍历到i/2即可
        for (j = 1; j <= i/2; j++) {
            if (i % j == 0) {
                sum += j;
            }
        }
        
        if (sum == i) {
            printf("%d its factors are ", i);
            
            int first = 1;
            for (j = 1; j <= i/2; j++) {
                if (i % j == 0) {
                    if (first) {
                        printf("%d", j);
                        first = 0;
                    } else {
                        printf(",%d", j);
                    }
                }
            }
            printf("\n");
        }
    }
    
    return 0;
}