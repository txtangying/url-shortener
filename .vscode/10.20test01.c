#include <stdio.h>
#include <windows.h>
#include <stdlib.h>
#define N 32

typedef int datatype_t; /*定义结构体*/
typedef struct
{
    datatype_t data[N]; /*使用数组表示顺序队列*/
    int front;
    int rear; 
}sequeue_t;

// 创建空的顺序队列
sequeue_t *sequeue_create()
{
    sequeue_t *sq;
    // 动态分配内存给队列结构体
    sq = (sequeue_t*)malloc(sizeof(sequeue_t));
    
    // 初始化队头和队尾指针
    sq->front = sq->rear = 0;
    
    return sq;
}

int sequeue_full(sequeue_t *sq){
    return sq->front==(sq->rear+1) ? 1:0;
}

/*判断顺序队列是否为空*/
int sequeue_empty(sequeue_t *sq){
    //当front值等于rear值时，为空队
    return sq->front==sq->rear ? 1:0;
}

/*入队*/
int sequeue_enter(sequeue_t *sq, datatype_t value)
{
    if (sequeue_full(sq))
    {
        printf("sequeue full\n");
        return -1;
    }
    // 入队
    sq->data[sq->rear] = value;
    // rear值加1，取余实现循环思想
    sq->rear = (sq->rear + 1) % N;
    return 0;
}

/*出队*/
datatype_t sequeue_out(sequeue_t *sq)
{
    datatype_t value;
    if(sequeue_empty(sq))
    {
        printf("sequeue empty\n");
        return -1;
    }
    //获取出队的结点数据
    value = sq->data[sq->front];
    //front的值加1,取余实现循环思想
    sq->front = (sq->front + 1) % N;
    //返回出队的数据 
    return value;
}

int main(int argc,const char*argv[]){
    SetConsoleOutputCP(CP_UTF8);
    sequeue_t *sq;
    sq=sequeue_create();

    sequeue_enter(sq,10);
    printf("%d\n",sequeue_out(sq));

    sequeue_enter(sq,20);
    printf("%d\n",sequeue_out(sq));

    printf("==========\n");

    sequeue_enter(sq,30);
    printf("%d\n",sequeue_out(sq));

    sequeue_enter(sq,100);
    printf("%d\n",sequeue_out(sq));

    return 0;
}