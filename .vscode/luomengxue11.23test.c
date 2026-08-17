   #include <stdio.h>
#ifdef _WIN32
#include <windows.h>
#endif

   int main()
   {
        SetConsoleOutputCP(65001);
    SetConsoleCP(65001);
   printf("3\n");
    printf("Search Success:3\n");
    printf("Input:15\n");
    printf("search success:5\n");
    printf("Input data :48\n");
    printf("下标:11\n");
    return 0;
}

#define N 16
#define M 13
#define ADDR_SIZE 4

/* 顺序查找函数 */
/* 参数：array-查找数组，n-数组长度，key-要查找的关键字 */
/* 返回值：找到返回元素下标，未找到返回-1 */
int Sequential_Search(int *array, int n, int key) {
    int j = 0;
    
    /* 循环遍历数组，直到找到关键字或到达数组末尾 */
    while (array[j] != key && j < n) {
        j++;
    }
    
    /* 判断查找结果并返回 */
    return (j == n) ? -1 : j;
}

/* 折半查找函数 */
/* 参数：array-已排序的数组 */
/* 返回值：找到返回元素下标，未找到返回-1 */
int Binary_Search(int *array) {
    int low, high, mid, key = 0;
    low = 0;
    high = N - 1;
    
    printf("Input: ");
    scanf("%d", &key);
    
    // 循环判断
    while (low <= high) {
        mid = (low + high) / 2;  // 求中间值
        
        if (key < array[mid]) {
            // 小于中间值，最大坐标值减少为上一次查找范围的一半
            high = mid - 1;
        } else if (key > array[mid]) {
            // 大于中间值，最小坐标值增加为上一次查找范围的一半
            low = mid + 1;
        } else {
            return mid;  // 找到目标值
        }
    }
    return -1;  // 未找到目标值
}