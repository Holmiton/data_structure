#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// 二叉树节点结构
typedef struct BiTNode {
    char data;
    struct BiTNode* lchild, * rchild;
} BiTNode, * BiTree;

// 函数声明
void CreateBiTree(BiTree* T);
void PrintBiTree(BiTree T);
void Serialize(BiTree T, char* str, int* index);
void Deserialize(BiTree* T, const char* str, int* index);
void DestroyBiTree(BiTree* T);

// 创建二叉树（以先序顺序输入）
void CreateBiTree(BiTree* T) {
    char ch;
    scanf_s("%c", &ch);
    if (ch == ' ' || ch == '\n') {
        *T = NULL;
    }
    else {
        *T = (BiTree)malloc(sizeof(BiTNode));
        if (!*T) {
            exit(1);
        }
        (*T)->data = ch;
        CreateBiTree(&(*T)->lchild);
        CreateBiTree(&(*T)->rchild);
    }
}

// 以括号表示法输出二叉树
void PrintBiTree(BiTree T) {
    if (T) {
        printf("%c", T->data);
        if (T->lchild || T->rchild) {
            printf("(");
            PrintBiTree(T->lchild);
            if (T->rchild) {
                printf(",");
                PrintBiTree(T->rchild);
            }
            printf(")");
        }
    }
}

// 序列化二叉树（先序遍历）
void Serialize(BiTree T, char* str, int* index) {
    if (T == NULL) {
        str[(*index)++] = '#';
        return;
    }

    str[(*index)++] = T->data;
    Serialize(T->lchild, str, index);
    Serialize(T->rchild, str, index);
}

// 反序列化二叉树
void Deserialize(BiTree* T, const char* str, int* index) {
    if (str[*index] == '\0') return;

    if (str[*index] == '#') {
        (*index)++;
        *T = NULL;
        return;
    }

    *T = (BiTree)malloc(sizeof(BiTNode));
    if (!*T) {
        exit(1);
    }
    (*T)->data = str[(*index)++];
    Deserialize(&(*T)->lchild, str, index);
    Deserialize(&(*T)->rchild, str, index);
}

// 销毁二叉树
void DestroyBiTree(BiTree* T) {
    if (*T) {
        DestroyBiTree(&(*T)->lchild);
        DestroyBiTree(&(*T)->rchild);
        free(*T);
        *T = NULL;
    }
}

int main() {
    BiTree b = NULL, b1 = NULL;
    char str[100] = { 0 };
    int index = 0;

    printf("请输入二叉树的先序序列（空节点用空格表示，结束按回车）:\n");
    CreateBiTree(&b);

    printf("\n括号表示法输出二叉链b: ");
    PrintBiTree(b);
    printf("\n");

    index = 0;
    Serialize(b, str, &index);
    str[index] = '\0';
    printf("\n序列化结果str: %s\n", str);

    index = 0;
    Deserialize(&b1, str, &index);

    printf("\n括号表示法输出二叉链b1: ");
    PrintBiTree(b1);
    printf("\n");

    DestroyBiTree(&b);
    DestroyBiTree(&b1);

    return 0;
}