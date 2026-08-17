# include <stdio.h>
# include <stdlib.h>
# include <windows.h>

typedef int datatype_t;

//定义结构点结构体
typedef struct node
{
    datatype_t data;//数据域
    struct node *next;//指针域，指针指向下一个结点
}linklist_t;

//创建空单链表，本质是为头结点申请空间
linklist_t *linklist_creat(){
    linklist_t *h= (linklist_t *)malloc(sizeof(linklist_t));
    //初始化
    h->next = NULL;
    return h;
}

//子函数，参数1为指向头结点的指针，参数2为新结点的数据
int linklist_head_insert(linklist_t *h, datatype_t value) {
    linklist_t *temp;
    //为新插入的数据结点申请空间
    temp = (linklist_t *)malloc(sizeof(linklist_t));
    temp->data = value;     //为新插入结点的数据赋值数据
    temp->next = h->next;   //将头结点指针指向的下一个结点的地址赋值给新结点的指针
    h->next = temp;         //将头结点指针指向新的结点
    return 0;
}



//子函数，末尾插入数据结点，参数1为指向头结点的指针，参数2为插入的数据
int linklist_tail_insert(linklist_t *h, datatype_t value){
    linklist_t *temp;
    //为需要插入的数据结点申请内存空间
    temp=(linklist_t *)malloc(sizeof(linklist_t));
    //为需要插入的数据结点赋值数据
    temp->data=value;
    //遍历整个单链表，找到最后一个结点
    while(h->next!=NULL){
        h=h->next;
    }
    h->next=temp;//插入结点
    temp->next=NULL;
    return 0;
}

//子函数，顺序插入数据结点，参数1为指向头结点的指针，参数2为插入的数据
int linklist_sort_insert(linklist_t *h, datatype_t value)
{
    linklist_t *temp;
    //为需要插入的数据结点申请内存空间
    temp = (linklist_t *)malloc(sizeof(linklist_t));
    //为需要插入的数据结点赋值数据
    temp->data = value;
    //遍历单链表，并进行判断是否插入
    while (h->next != NULL && h->next->data < value)
    {
        h = h->next;
    }
    //采用头插法的思想插入结点
    temp->next = h->next;
    h->next = temp;
    return 0;
}

//子函数，选择位置插入数据结点
//参数1为指向头结点的指针，参数2为插入结点的数据，参数3为需要插入的位置
int linklist_pos_insert(linklist_t *h, datatype_t value, int pos) {
    int i = 0;
    //为新插入的数据结点申请内存空间
    linklist_t *temp = (linklist_t *)malloc(sizeof(linklist_t));
    //为新插入的数据结点赋值数据
    temp->data = value;

    //判断位置，找到需要插入数据结点的位置
    while (i < pos && h->next != NULL) {
        h = h->next;
        i++;
    }

    //使用头插法的思想，插入数据结点
    temp->next = h->next;
    h->next = temp;

    return 0;
}//子函数，参数为单链表的结点地址

int linklist_show(linklist_t *h) {
    //判断该结点的下一个结点是否存在，存在则移动指针
    while(h->next != NULL) {
        h = h->next;        //将指针指向下一个结点的地址
        printf("%d ", h->data);  //打印结点数据
    }
    printf("\n");
    return 0;
}

// 子函数，参数为指向头结点的指针
int linklist_delete_head(linklist_t *h) {
    // 此操作也能实现删除，但需要删除的结点不会释放
    // 结点使用的内存不释放，容易造成资源浪费
    // h->next = h->next->next;
    
    // **************************
    // 推荐使用以下方法
    linklist_t *temp;   // 定义指针，接受删除的结点
    datatype_t value;

    temp = h->next;     // 将需要删除的结点的地址赋值给新定义的指针
    value = temp->data; // 获取需要删除的结点的数据

    h->next = temp->next; // 将头结点的指针重新指向需要删除结点的下一个结点

    free(temp);        // 释放删除结点占有的内存空间
    temp = NULL;       // 定义的指针指向空，避免成为野指针

    return value;      // 返回被删除结点的数据
}

int linklist_delete_value(linklist_t *h, datatype_t value) {
    linklist_t *p = NULL;
    while (h->next != NULL) {
        if (h->next->data == value) {
            // 判断下一个结点是否为空
            // 判断结点数据是否为指定数据
            p = h->next;
            h->next = p->next;
            free(p);
            p = NULL;
            return 0;
        } else {
            h = h->next; // 判断为否，移动到下一个结点
        }
    }
    printf("no value\n"); // 无匹配的结点时，输出提示信息
    return -1;
}

//子函数，修改节点中的数据
//参数1为指向头节点的指针，参数为指定的数据，参数3为新修改的数据
int linklist_change(linklist_t *h, datatype_t old_value, datatype_t new_value) 
{
    // 循环遍历整个链表，查找是否有匹配的结点
    while(h->next != NULL)
     {
        if(h->next->data == old_value) 
        { // 如果有数据匹配的结点
            h->next->data = new_value;   // 修改结点中的数据
            return 0;
        }
         else 
         {
            h = h->next;                 // 如果未找到则继续对比下一个结点
        }
    }
}

//子函数，将链表数据翻转，参数为指向头结点的指针
int linklist_recover(linklist_t *h){
    linklist_t *q = NULL;
    //将链表中的头结点与其他结点断开，并将指针p指向首个带数据的结点
    linklist_t *p = h->next;
    h->next = NULL;
    while(p != NULL){ //判断下一个结点是否存在
        //核心操作
        q = p;        //将q指向与p指向相同的结点
        p = p->next;  //移动指针p，将p指向下一个结点
        //头插法，重新开始插入数据
        q->next = h->next;
        h->next = q;  //将q指向的结点重新插入
    }
    return 0;
}

//子函数，合并链表
//参数1为指向链表1的头结点的指针，参数2为指向链表2的头结点的指针
int linklist_merge(linklist_t *h1, linklist_t *h2)
{
    linklist_t *p = h1->next; //使用指针p指向链表1的首个含有数据的结点
    linklist_t *q = h2->next; //使用指针q指向链表2的首个含有数据的结点
    //使用指针1指向链表1的头结点，该头结点将作为新链表的头结点
    linklist_t *l = h1;
    free(h2); //释放链表2头结点使用的内存空间
    //循环判断，链表是否还有结点
    while(p && q)
    {
        //对比两个链表中结点的值，从第一个结点开始
        if(p->data <= q->data){
            l->next = p; //将结点连接到1指向的新链表
            l = p; //移动指针1指向新连入的结点
            p = p->next; //移动指针p指向链表1的下一个结点，用于后续对比
        }
        else{
            l->next = q; //将结点连接到1指向的新链表
            l = q; //移动指针1指向新连入的结点
            q = q->next; //移动指针q指向链表2的下一个结点，用于后续对比
        }
    }
            if(p == NULL){ //如果链表1中的结点对比完
            l->next = q; //直接将链表2剩余的结点连接到新链表
        }
        if(q == NULL){ //如果链表2中的结点对比完
            l->next = p; //直接将链表1剩余的结点连接到新链表
        }
}

/*int linklist_search(linklist_t *h, datatype_t value) {
    linklist_t *current = h->next; // 使用临时指针，从第一个数据结点开始
    int pos = 0;
    while (current != NULL) {
        if (current->data == value) {
            return pos;
        }
        current = current->next;
        
        pos++;
    }
    printf("no value\n");
    return -1;
}*/


//子函数，根据指定数据查找匹配的数据结点，输出结点下标
//参数1为指向头结点的指针，参数2为指定的数据
int linklist_search(linklist_t *h, datatype_t value) 
{
    int pos = 0;
    //遍历整个链表，查找是否有匹配的结点 
    {
        if (h->next->data == value) 
        {
            return pos; //返回下标值
        }
        else
        {
            h = h->next; //如果未找到则继续对比下一个结点
            pos++;
        }
    }
    printf("no found\n"); 
    //未发现匹配的结点，输出提示信息
    return -1; 
    //返回异常，表示未发现匹配结点
}

int main(int arge, const char *argv[])
{
    linklist_t *h1;
    h1 = linklist_creat();

    SetConsoleOutputCP(CP_UTF8);

    printf("尾插法：");
    linklist_tail_insert(h1,70);
    linklist_tail_insert(h1,50);
    linklist_show(h1);

    printf("头插法：");
    linklist_head_insert(h1,30);
    linklist_show(h1);

    printf("指定插入：");
    linklist_pos_insert(h1,10,1);
    linklist_show(h1);

    printf("有序插入：");
    linklist_tail_insert(h1,20);
    linklist_show(h1);

    printf("删除指定：");
    linklist_delete_value(h1, 50);
    linklist_show(h1);

    printf("删除头：");
    linklist_delete_head(h1);
    linklist_show(h1);

    printf("修改元素20变50:");
    linklist_change(h1,20,50);
    linklist_show(h1);

    printf("查找元素50:");
    //linklist_search(h1,90);
    //linklist_show(h1);
    int pos = linklist_search(h1,50);
    printf("%d\n",pos);

    printf("反转：");
    linklist_recover(h1);
    linklist_show(h1);

    linklist_t *h2;
    h2 = linklist_creat();
    linklist_tail_insert(h2,80);
    linklist_tail_insert(h2,60);
    linklist_tail_insert(h2,40);
    linklist_tail_insert(h2,90);
    printf("第二个链表为：");
    linklist_show(h2);

    printf("合并链表");
    linklist_merge(h1,h2);
    linklist_show(h1);

    printf("链表不为空：");
    linklist_show(h1);
    return 0;
}
/*
//子函数，参数1为指向头结点的指针，参数2为新结点的数据
int linklist_head_insert(linklist_t *h, datatype_t value){
    linklist_t *temp;
    //为新插入的数据结点申请空间
    temp = (linklist_t *)malloc(sizeof(linklist_t));
    temp->data = value;
    //为新插入结点的数据域赋值数据
    temp->next = h->next;
    //将头结点指针指向的下一个结点的地址赋值给新结点的指针
    h->next = temp;
    //将头结点指针指向新的结点
    return 0;
}
// 在单链表指定位置插入节点
int linklist_pos_insert(linklist *l, int pos, data_t value) {
    // 1. 判断链表和位置是否合法
    if (l == NULL || pos < 0) {
        return -1;
    }

    // 2. 创建新节点
    linklist new_node = (linklist)malloc(sizeof(listnode));
    if (new_node == NULL) {
        return -1; // 内存分配失败
    }
    new_node->data = value;
    new_node->next = NULL;

    // 3. 如果插入位置是0（头插法）
    if (pos == 0) {
        new_node->next = *l;
        *l = new_node;
        return 0;
    }

    // 4. 寻找第pos-1个节点
    linklist temp = *l;
    for (int i = 0; i < pos - 1; i++) {
        if (temp == NULL) {
            free(new_node); // 位置超出链表长度，释放新节点内存
            return -1;
        }
        temp = temp->next;
    }

    // 5. 执行插入操作
    if (temp != NULL) {
        new_node->next = temp->next;
        temp->next = new_node;
    } else {
        free(new_node); // 位置超出链表长度，释放新节点内存
        return -1;
    }

    return 0;
}

// 展示单链表节点数据
int linklist_show(linklist l) {
    // 1. 判断链表是否合法
    if (l == NULL) {
        return -1;
    }

    // 2. 遍历链表并打印每个节点的数据
    while (l != NULL) {
        printf("%d ", l->data);
        l = l->next;
    }
    puts(""); // 打印换行符，使输出更美观

    return 0;
}
*/