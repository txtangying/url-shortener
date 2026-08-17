#include <stdio.h>
#include <windows.h>
#define N 32

typedef int datatype_t;

typedef struct{
    /*结构体定义*/ 
    datatype_t data[N];
     /*使用数组表示顺序栈，栈中的元素不固定，这里为整型*/ 
    int top; 
    /*数组下标，表示栈顶位置*/ 
    }seqstack_t;

/*判断栈是否为满*/
int seqstack_full(seqstack_t *s)
    { 
        /*判断 top 是否等于最大值 N，等于 N 返回 1，表示栈满，否则返回 0*/ 
        return s->top == N ? 1 : 0; 
    } 

/* 判断栈是否为空 */
int seqstack_empty(seqstack_t *s)
{
    return s->top == 0;

}

/* 栈初始化 */
void seqstack_init(seqstack_t *s)
{
    s->top = 0;
}

/*参数 1 为描述栈的结构体指针，参数 2 为入栈的数据*/
int seqstack_push(seqstack_t *s, datatype_t value)
{
    if(seqstack_full(s))
    {
        printf("seqstack full\n");
        return -1;
    }
    
    /*入栈，本质为将数据保存至数组*/
    s->data[s->top] = value;
    s->top++; /*top 值加 1*/
    
    return 0;
}

/*参数为描述栈的结构体指针*/
int seqstack_pop(seqstack_t*s){
    datatype_t value;
    if(seqstack_empty(s)){
        printf("seqstack empty\n"); return -1;
    }
    /*获取栈顶数据结点*/
    value = s->data[s->top - 1];
    s->top--; /*top 值减 1*/
    printf("%d\n", value);
    return value; /*返回栈顶数据*/
}

/*获取栈顶结点数据*/
int seqstack_get_pop(seqstack_t *s){ 
    /*直接返回栈顶结点的数据*/ 
    return s->data[s->top - 1];
} 

/*显示栈中所有结点数据*/
int seqstack_show(seqstack_t *s){
    int i = 0; 
    /*遍历整个栈中的所有结点*/
    for(i = 0; i < s->top; i++) {
    printf("%d ", s->data[i]);
    } 
    printf("\n"); 
    return 0; 
} 



int main(){

    SetConsoleOutputCP(CP_UTF8);

    seqstack_t ta;
    int value;

    seqstack_init(&ta);

    seqstack_push(&ta,10);
    seqstack_push(&ta,20);
    seqstack_push(&ta,30);
    seqstack_push(&ta,40);
    seqstack_show(&ta);

    seqstack_pop(&ta);
    seqstack_pop(&ta);
    seqstack_show(&ta);
    return 0;
}