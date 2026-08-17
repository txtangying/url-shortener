#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#ifdef _WIN32
#include <windows.h>
#endif

#define N 16
#define M 8

// 获取数组有效长度
int get_length(int arr[], int max_size) {
    int i;
    for (i = 0; i < max_size; i++) {
        if (arr[i] == 0) {
            return i;
        }
    }
    return max_size;
}

// 最后数组
int length(int arr[N]) {
    int i;
    for (i = 0; i <= N; i++) {
        if (arr[i] == 0) {
            return i-1;
        }
    }
    
}

// 打印数组元素
void print_array(int arr[], int len) {
    int i;
    for (i = 0; i < len; i++) {
        printf("%4d", arr[i]);
    }
    printf("\n");
}

// 直接选择排序算法
void selection_sort(int arr[], int len) {
    int i, j, min_index, temp;
    
    for (i = 0; i < len - 1; i++) {
        min_index = i;
        
        // 在未排序部分找到最小元素
        for (j = i + 1; j < len; j++) {
            if (arr[j] < arr[min_index]) {
                min_index = j;
            }
        }
        
        // 交换找到的最小元素与当前位置元素
        if (min_index != i) {
            temp = arr[i];
            arr[i] = arr[min_index];
            arr[min_index] = temp;
        }
        
    }
}


// 交换函数 - 使用异或操作优化，无需临时变量
void Swap(int *a, int *b) {
    if (a != b) { // 防止同一地址交换导致归零
        *a ^= *b;
        *b ^= *a;
        *a ^= *b;
    }
}

// 优化的堆调整函数
void Adjust_Heap(int *arrr, int parent, int lan) {
    int child = 2 * parent + 1; // 左子节点
    int temp = arrr[parent]; // 保存父节点值
    
    while (child < lan) {
        // 选择较大的子节点
        if (child + 1 < lan && arrr[child] < arrr[child + 1]) {
            child++;
        }
        
        // 如果父节点大于等于最大子节点，调整完成
        if (temp >= arrr[child]) {
            break;
        }
        
        // 将子节点值上移
        arrr[parent] = arrr[child];
        
        // 继续向下调整
        parent = child;
        child = 2 * parent + 1;
    }
    
    // 将初始父节点值放到最终位置
    arrr[parent] = temp;
}

// 构建初始堆 - 使用更高效的构建方式
void Make_Heap(int *arrr, int n) {
    // 从最后一个非叶子节点开始调整
    for (int i = n / 2 - 1; i >= 0; i--) {
        Adjust_Heap(arrr, i, n);
    }
}

// 优化的堆排序主函数
void Heap_Sort(int *arrr, int lan) {
    if (lan <= 1) return; // 边界条件检查
    
    Make_Heap(arrr, lan); // 构建初始大顶堆
    
    for (int i = lan - 1; i > 0; i--) {
        Swap(&arrr[0], &arrr[i]); // 将最大值移到末尾
        Adjust_Heap(arrr, 0, i); // 调整剩余堆
    }
}

// 验证堆是否满足大顶堆性质
bool Validate_Heap(int *arrr, int lan) {
    for (int i = 0; i <= lan / 2 - 1; i++) {
        int left = 2 * i + 1;
        int right = 2 * i + 2;
        
        if (left < lan && arrr[i] < arrr[left]) return false;
        if (right < lan && arrr[i] < arrr[right]) return false;
    }
    return true;
}

// 打印数组
void Print_Array(int *arrr, int lan) {
    for (int i = 0; i < lan; i++) {
        printf("%d ", arrr[i]);
    }
    printf("\n");
}

int main(int argc, const char *argv[]) {
    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);

    int arr[N] = {2, 4, 7, 1, 12, 3, 5, 24, 16};
    int len=get_length(arr,N);
    printf("最后一个元素下标:%d\n ",length(arr));
    selection_sort(arr,len);
    printf("排序后数组: ");
    print_array(arr, len);
    
    int a[M] = {10, 15, 2, 7, 11, 6, 8, 5};
    
    printf("原始数组: ");
    Print_Array(a, M);
    
    // 执行堆排序
    Heap_Sort(a, M);
    
    printf("排序后数组: ");
    Print_Array(a, M);


    return 0;
}