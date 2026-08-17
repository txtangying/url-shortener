#include <stdio.h>
#include <stdlib.h>

#ifdef _WIN32
#include <windows.h>
#endif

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

// 定义索引表
typedef struct {
    int key;        // 块内最大关键字
    int address;    // 块的起始地址
} IndexTable;

// 结点信息表
typedef struct {
    int key;        // 数据元素的关键字
} NodeTable;

// 利用二分查找，定位块号
// idx为索引表，m为块数，key为需要查找的数据，函数返回关键字所在的块号
int BinSearch(IndexTable index[], int m, int key) {
    int low = 0, high = m - 1;
    
    while (low <= high) {
        int mid = (low + high) / 2;
        
        if (key == index[mid].key) {
            return mid;
        } else if (key < index[mid].key) {
            high = mid - 1;
        } else {
            low = mid + 1;
        }
    }
    
    // 查找完毕后，high为key所在的前一个块的块号
    return low;
}

// 分块查找
// node为数据表，n为数据表的长度，idx为索引表，
// m为索引表的长度（即块数），s为块长，key为待查询的关键字
int BlkSearch(NodeTable node[], int n, IndexTable index[], int m,int s, int key) {
    int i = BinSearch(index, m, key);  // 分块查找，找到key值所在的块
    if(i< 0 || i>= m){
        return -1;
    }
    int begin = index[i].address;     // 获得key所在的块的起始地址
    int end;                    // key所在的块的结尾地址
    // 锁定key所在块的地址范围
    if (i == m - 1) {
        // 如果在最后一个块中，结尾地址就是n
        end = n;
    } else {
        end = index[i + 1].address;
    }
    
    // 在块内顺序查找，找到返回下标，找不到则返回-1
    for (int j = begin; j < end; j++) {
        if (node[j].key == key) {
            return j;
        }
    }
    return -1;
}

typedef struct node {
    int data;
    struct node *next;
} HASH;

/* 创建哈希表，长度为13 */
HASH **create_hash() {
    HASH **h = (HASH **)malloc(M * ADDR_SIZE);
    int i = 0;
    
    for (i = 0; i < M; i++) {
        h[i] = (HASH *)malloc(sizeof(HASH));
        h[i]->next = NULL;
    }
    
    return h;
}

/* 向哈希表中插入数据 */
int insert_hash(HASH **h, int data) {
    // 计算哈希地址
    int key = data % M;
    HASH *p = h[key];
    
    // 为新插入的关键字申请存储空间
    HASH *temp = (HASH *)malloc(sizeof(HASH));
    temp->data = data;  // 赋值数据
    
    // 采用头插法将关键字插入到对应哈希地址的链表中
    temp->next = p->next;
    p->next = temp;
    
    return 0;
}

/* 输出链表中的关键字 */
int show_hash_table(HASH *head) {
    if (head->next == NULL) {
        printf("链表为空\n");
        return 0;
    }
    
    // 遍历链表，打印数据
    HASH *p = head->next;
    while (p != NULL) {
        printf("%d ", p->data);
        p = p->next;
    }
    printf("\n");
    
    return 0;
}

/* 查找关键字 */
int search_hash_table(HASH **h, int data) {
    // 将查询的值对哈希表长度取余，得到哈希地址
    // 与插入关键字时计算哈希地址的方式相同
    int key = data % M;
    HASH *p = h[key];  // 找到哈希地址对应的链表
    
    // 对比要查找的数据
    while (p->next != NULL) {
        if (p->next->data == data) {
            // 找到返回1
            return 1;
        }
        // 继续向下一个结点查找
        p = p->next;
    }
    
    // 没有找到
    return 0;
}

/* 显示整个哈希表 */
int show_all_hash_table(HASH **h) {
    int i;
    for (i = 0; i < M; i++) {
        printf("哈希地址 %d: ", i);
        show_hash_table(h[i]);
    }
    return 0;
}

int main(int argc, const char *argv[]) {
    int i,j,z,key,value;
    int array[N] = {0};  // 定义并初始化数组
    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);
    //为数组填充测试数据 0-15
    for (i = 0; i < N-5; i++) {
        array[i] = i;
    }
    
    printf("请输入要查找的关键字: ");
    scanf("%d", &key);  // 获取用户输入的关键字//////////////////////////////////////
    
    value = Sequential_Search(array, N, key);  // 调用顺序查找函数
    
    //输出查找结果
    if (value == -1) {
        printf("Search fail\n");  // 查找失败
    } else {
        printf("Search Success: 元素 %d 的下标为 %d\n", key, value);  // 查找成功
    }

    // 初始化有序表（数组），值为10到25
    for (j = 0; j < N; j++) {
        array[j] = 10 + j;
    }
    
    value = Binary_Search(array);  // 调用折半查找函数
    
    if (value == -1) {
        printf("search fail\n");  // 查找失败
    } else {
        printf("search success: %d\n", value);  // 查找成功输出下标
    }
    
    int a[18] = {22, 12, 13, 8, 9, 20, 33, 42, 44, 38, 24, 48, 60, 58, 74, 49, 86, 53};
    NodeTable node[18];
    
    // 初始化结点信息表
    for (i = 0; i < 18; i++) {
        node[i].key = a[i];
    }
    
    int b = 18 / 6;  // 总个数除以块长，得到数据块的数量
    
    // 建立索引表，赋值块中的最大值以及起始地址
    IndexTable index[3];
    index[0].key = 22; index[0].address = 0;
    index[1].key = 48; index[1].address = 6;
    index[2].key = 86; index[2].address = 12;
    
    // 输入查找数据
    printf("Input data: ");
    scanf("%d", &key);
    
    // 调用子函数分块查找
    int rst = BlkSearch(node, 18, index, 3, 6,key);
    
    if (rst == -1) {
        printf("Search fail\n");
    } else {
        printf("下标: %d\n", rst);
    }

    int data[] = {19, 14, 23, 1, 68, 20, 84, 27, 55, 11, 10, 79};
    int n = sizeof(data) / sizeof(data[0]);
    
    // 创建哈希表
    HASH **hash_table = create_hash();
    
    // 向哈希表中插入数据
    for (z = 0; z < n; z++) {
        insert_hash(hash_table, data[z]);
    }
    
    // 显示整个哈希表
    //printf("哈希表内容：\n");
    //show_all_hash_table(hash_table);
    
    // 查找关键字
    printf("请输入要查找的关键字: ");
    scanf("%d", &key);
    
    if (search_hash_table(hash_table, key)) {
        printf("关键字 %d 在哈希表中\n", key);
    } else {
        printf("关键字 %d 不在哈希表中\n", key);
    }
    return 0;
}




