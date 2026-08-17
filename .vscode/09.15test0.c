#include <stdio.h>
#include <stdlib.h>
#define N 32

typedef int datatype_t;
typedef struct node{
    datatype_t data;
    struct node *next;
}linklist_t;

typedef int datatype_t;
typedef struct{
    datatype_t data[N];
    int last;
}
seqlist_t;
seqlist_t*seqlist_creste()
{
    seqlist_t*sl=(seqlist_t*)malloc(sizeof(seqlist_t));
    sl->last= -1;
    return sl;
}
int main(int argc,const char*argv[])
{
    seqlist_t*sl;
    sl=seqlist_creste();
    return 0;
}