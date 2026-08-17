#include <stdio.h>
#include <stdlib.h>

#define N 100  // 假设N的值为100，需要根据实际情况定义
typedef int datatype_t;
/*定义结构体*/
typedef struct {
    datatype_t data[N];
    int last;
} seqlist_t;

/*子函数判断顺序表是否为满*/
int seqlist_full(seqlist_t *l) {
    return l->last == N-1 ? 1 : 0;
}

/*子函数，判断顺序表是否为空*/ 
int seqlist_empty(seqlist_t *l){ 
  return l->last == -1 ? 1 : 0; 
} 

/*删除指定数据*/
int seqlist_pos_delete(seqlist_t *l, int pos){ 
 datatype_t value; 
 int i = 0; 
 /*判断顺序表是否为空*/ 
 if(seqlist_empty(l)){ 
 printf("seqlist empty\n"); 
 return -1; 
 } 
 /*判断指定删除的结点位置是否合理*/ 
 if(pos < 0 || pos > l->last){ 
 printf("pos value invalied input\n"); 
 return -1; 
 } 
 /*通过 for 循环将顺序表中下标位置大于 pos 的结点依次向前移动一个存储单元*/ 
 value = l->data[pos]; 
 for(i = pos; i < l->last; i++){ 
 l->data[i] = l->data[i + 1]; 
 } 
 l->last--; /*删除结点，末尾结点下标减 1*/ 
 return value; 
} 

//删除最后一个数据
int seqlist_delete(seqlist_t *l){ 
 if(seqlist_empty(l)){ /*判断顺序表是否为空*/ 
 printf("seqlist empty\n"); 
 return -1; 
 } 
 datatype_t value; 
 value = l->data[l->last]; /*获取最后一个结点的值*/ 
 l->last--; /*数组最后一个元素的下标向前移动等同于删除最后的元素*/ 
 return value; 
}
/*子函数插入数据结点*/
int seqlist_insert(seqlist_t *l, int value) {
    if(seqlist_full(l)) {
        printf("seqlist full\n");
        return -1;
    }
    
    l->last++;
    l->data[l->last] = value;
    
    return 0;
}

/*子函数，指定位置插入结点*/
int seqlist_pos_insert(seqlist_t *l, int pos, datatype_t value) {
    int i = 0;
    if(seqlist_full(l)) {
        printf("seqlist full\n");
        return -1;
    }
    
    if(pos < 0 || pos > l->last+1) {
        printf("pos value invalied input\n");
        return -1;
    }
    
    /*通过 for 循环将顺序表中下标位置大于 pos 的结点依次向后移动一个存储单元*/
    for(i = l->last + 1; i > pos; i--) {
        l->data[i] = l->data[i - 1];
    }
    
    /*将新结点的值赋值到数组的指定位置即完成插入*/
    l->data[pos] = value;
    l->last++; //插入结点，末尾结点下标加 1
    
    return 0;
}

/*子函数显示结点数据 显示顺序表中的内容*/
int seqlist_show(seqlist_t *l) {
    int i = 0;
    for(i = 0; i <= l->last; i++) {
        printf("%d ", l->data[i]); //输出结点中的数据
    }
    printf("\n");
    return 0;
}

//修改结点数据
/*第 2 个参数用来确认满足条件的数据结点，第 3 个参数为结点的新数据*/ 
int seqlist_change(seqlist_t *l, datatype_t old_value, datatype_t new_value){ 
 int i = 0; 
 for(i = 0; i <= l->last; i++){ /*for 循环遍历整个顺序表*/ 
 if(l->data[i] == old_value){ /*找到满足条件的数据结点*/ 
 l->data[i] = new_value; /*将结点中的数据替换为新数据*/ 
 return 0; 
 } 
 } 
 printf("input value no exist\n"); /*找不到满足条件的结点，输出提示*/ 
 return -1; /*返回-1 表示异常结束，未找到匹配结点*/ 
 }

 // 删除重复数据结点
 int seqlist_purge(seqlist_t *l)
 {
    int i = 0, j = 0;
    for(i = 0; i < l->last; i++)
    {
         for(j = i+1; j <= l->last; j++)
         {
             if(l->data[i] == l->data[j])
             {
                 seqlist_pos_delete(l, j);
                     j--;
             }
         }
    }
    return 0;
 }

/*创建空的顺序表*/
seqlist_t *seqlist_create() {
    /*使用 malloc()函数在内存上申请一块连续的空间，大小为 sizeof(seqlist_t)*/
    /*seqlist_t 为结构体的类型*/
    seqlist_t *sl = (seqlist_t *)malloc(sizeof(seqlist_t));
    
    sl->last = -1;
    
    return sl;
}

/*主函数*/
int main(int argc, const char *argv[]) {
    seqlist_t *sl; /*定义结构体指针*/
    sl = seqlist_create(); /*调用子函数创建空的顺序表*/
    
    seqlist_full(sl); /*判断顺序表是否为满*/
    
    seqlist_insert(sl, 10); /*顺序表插入数据*/
    seqlist_insert(sl, 20);
    seqlist_insert(sl, 30);
    seqlist_insert(sl, 40);
    
    seqlist_show(sl); /*显示插入结点的数据，判断是否插入成功*/

    seqlist_change(sl,30,20);
    seqlist_show(sl);
    
    seqlist_purge(sl);
    seqlist_show(sl);

    seqlist_full(sl); /*判断顺序表是否为满*/
    seqlist_insert(sl,30);
    seqlist_insert(sl,50);
    seqlist_insert(sl,70);
    //seqlist_pos_insert(sl, 0, 5); /*顺序表再次插入数据*/
    //seqlist_pos_insert(sl, 2, 15);
    //seqlist_pos_insert(sl, 4, 25);
    //seqlist_pos_insert(sl, 6, 35);
    
    seqlist_show(sl);

    //seqlist_empty(sl);/*子函数，判断顺序表是否为空*/
    //seqlist_delete(sl);
    //seqlist_pos_delete(sl,2);
    //seqlist_show(sl);

    
    return 0;
}
