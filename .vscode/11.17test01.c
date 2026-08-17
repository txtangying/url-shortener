//完全二叉树的先序遍历、中序遍历、后序遍历

#include <stdio.h>
#include <stdlib.h>

typedef int datatype_t;

typedef struct node_t {
    datatype_t data;           //保存结点数据
    struct node_t *lchild, *rchild;  //指针，指向左右子树
} btree_t;

//子函数，创建一棵完全二叉树
//参数1为树的结点个数，参数2为起始结点编号
btree_t *btree_create(int n, int i) {
    btree_t *t;
    //使用 malloc() 函数为结点申请内存空间
    t = (btree_t *)malloc(sizeof(btree_t));
    //将结点编号作为数据，保存至 data 中
    t->data = i;
    
    //满足条件，说明结点有左孩子，编号为 2i
    if (2 * i <= n) {
        //递归调用，为左孩子的创建申请空间
        t->lchild = btree_create(n, 2 * i);
    } else { //不满足条件，则没有左孩子
        t->lchild = NULL;
    }
    
    //满足条件，说明结点有右孩子，编号为 2i+1
    if (2 * i + 1 <= n) {
        //递归调用，为右孩子的创建申请空间
        t->rchild = btree_create(n, 2 * i + 1);
    } else { //不满足条件，则没有右孩子
        t->rchild = NULL;
    }
    
    return t;
}

//子函数，先序遍历，参数为指向根结点的指针
int pre_order(btree_t *root) {
    //递归终止条件：如果当前结点为空，则返回
    if (root == NULL) {
        return 0;
    }
    
    //访问根节点：输出当前结点的数据
    printf("%d ", root->data);
    
    //递归遍历左子树
    pre_order(root->lchild);
    
    //递归遍历右子树
    pre_order(root->rchild);
    
    return 0;
}

//子函数，中序遍历，参数为指向根结点的指针
int in_order(btree_t *root) {
    //递归终止条件：如果当前结点为空，则返回
    if (root == NULL) {
        return 0;
    }
    
    //递归遍历左子树
    in_order(root->lchild);
    
    //访问根节点：输出当前结点的数据
    printf("%d ", root->data);
    
    //递归遍历右子树
    in_order(root->rchild);
    
    return 0;
}

//子函数，后序遍历，参数为指向根结点的指针
int after_order(btree_t *root) {
    //递归终止条件：如果当前结点为空，则返回
    if (root == NULL) {
        return 0;
    }
    
    //递归遍历左子树
    after_order(root->lchild);
    
    //递归遍历右子树
    after_order(root->rchild);
    
    //访问根节点：输出当前结点的数据
    printf("%d ", root->data);
    
    return 0;
}

//主函数
int main(int argc, const char *argv[]) {
    btree_t *t;
    //创建一棵完全二叉树，结点数为 10
    t = btree_create(10, 1);
    
    pre_order(t); //先序遍历
    printf("\n");
    
    in_order(t); //中序遍历
    printf("\n");
    
    after_order(t); //后序遍历
    printf("\n");
    
    return 0;
}

/*非完全二叉树的创建

#include <stdio.h>
#include <stdlib.h>

typedef char datatype_t;

typedef struct node_t {
    datatype_t data;           //保存结点数据
    struct node_t *lchild, *rchild;  //指针，指向左右子树
} ibtree_t;

//子函数，创建一个非完全二叉树（以前序遍历方式输入）
//输入示例：ABD#G##E##CF###
ibtree_t *ibtree_create() {
    datatype_t ch;
    //终端输入结点数据，手动判断是否需要创建左右孩子
    scanf("%c", &ch);
    
    //如果输入为'#'，则该结点为NULL，不再创建子树 
    if (ch == '#') {
        return NULL;
    }
    
    //使用 malloc() 函数为结点申请内存空间 
    ibtree_t *ibt = (ibtree_t *)malloc(sizeof(ibtree_t));
    // 将数据保存到结点
    ibt->data = ch;
    
    //递归调用，创建左孩子和右孩子
    ibt->lchild = ibtree_create();
    ibt->rchild = ibtree_create();
    
    return ibt;
}

//主函数 
int main(int argc, const char *argv[]) {
    ibtree_t *ibt;
    //创建一棵非完全二叉树
    ibt = ibtree_create();
    return 0;
}*/