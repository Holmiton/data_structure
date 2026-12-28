#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct BtNode {
	char data;
	struct BtNode* rchild, *lchild;
} BtNode;

int isOperator(char c) {
    return c == '+' || c == '-' || c == '*' || c == '/';
}

const char* strpbrk_reverse(const char* str, const char* chrs) {
    if (!str || !chrs) return NULL;

    // 从字符串的末尾开始向前遍历
    for (const char* p = str + strlen(str) - 1; p >= str; --p) {
        // 检查当前字符是否在目标字符集中
        for (const char* q = chrs; *q != '\0'; ++q) {
            if (*p == *q) {
                // 如果找到了，返回指向该字符的指针
                return p;
            }
        }
    }
    // 如果没有找到，返回NULL
    return NULL;
}

// 获取操作符优先级
//int rank(char op) {
//    if (op == '+' || op == '-') return 1;
//    if (op == '*' || op == '/') return 2;
//    return 0;
//}

//char* removeSpace(char* expr) {
//    char* c = (char*)malloc(sizeof(char) * 30);
//    if (!c) {
//        printf("str")
//    }
//    int i = 0, j = 0;
//    for (int i = 0; i < strlen(expr); i++) {
//        if (expr[i] != ' ') {
//            c[j++] = expr[i];
//        }
//    }
//    return c;
//
//}

BtNode* createNode(char data) {
    BtNode* node = (BtNode*)malloc(sizeof(BtNode));
    if (!node) {
        printf("memory allocation failed!\n");
        exit(-1);
    }
    node->data = data;
    node->rchild = NULL;
    node->lchild = NULL;
}

BtNode* exprToBt(char* expr) {
    //expr = removeSpace(expr);
    if (strlen(expr) == 1) {
        BtNode* node = createNode(expr[0]);
        return node;
    }
    else {
        const char* opmp = strpbrk_reverse(expr, "+-");
        if (!opmp) {
            const char* opmd = strpbrk_reverse(expr, "*/");
            char front[20], back[20];
            size_t frontlen = opmd - expr;
            
            strncpy_s(front, expr, frontlen);
            front[strlen(front)] = '\0';

            strcpy_s(back, opmd + 1);

            BtNode* node = createNode(*opmd);
            node->rchild = exprToBt(front);
            node->lchild = exprToBt(back);
            return node;
        }
        else {
            char front[20], back[20];
            size_t frontlen = opmp - expr;

            strncpy_s(front, expr, frontlen);
            front[strlen(front)] = '\0';

            strcpy_s(back, opmp + 1);
            BtNode* node = (BtNode*)malloc(sizeof(BtNode));
            if(!node) {
                printf("memory allocation failed!\n");
                exit(-1);
             }
            node->data = *opmp;
            node->rchild = exprToBt(front);
            node->lchild = exprToBt(back);
            return node;
        }
    }
}

void MidOrder(BtNode* root) {
    if (root != NULL) {
        MidOrder(root->rchild);
        printf("%c ", root->data);
        MidOrder(root->lchild);
    }
}

double calulate(BtNode* root) {
	if (!isOperator(root->data)) {//num
        return double(root->data - '0');
    }
    else {
        switch (root->data) {
        case '+': return calulate(root->rchild) + calulate(root->lchild);
        case '-': return calulate(root->rchild) - calulate(root->lchild);
        case '*': return calulate(root->rchild) * calulate(root->lchild);
        case'/':
            if (calulate(root->rchild) && calulate(root->lchild)) {
                return calulate(root->rchild) / calulate(root->lchild);
            }
            else {
                printf("math error!\n");
                return 0;
            }
        }
    }
}

int main(void) {
    printf("expression: \n");
    char expr[20];
    scanf_s("%s", expr, 20);
    BtNode* root = exprToBt(expr);
    MidOrder(root);
    printf("\n");
    double res = calulate(root);
    printf("result is: %f", res);
    return 0;
}