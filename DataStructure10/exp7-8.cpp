#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

// 定义二叉树节点
typedef struct Node {
    char type; // 'n' 数字, 'o' 运算符
    int value;
    struct Node* left;
    struct Node* right;
} Node;

// 栈相关定义
#define MAX_STACK 100

Node* nodeStack[MAX_STACK];
int top = -1;

void push(Node* node) {
    if (top >= MAX_STACK - 1) {
        printf("Stack overflow\n");
        exit(1);
    }
    nodeStack[++top] = node;
}

Node* pop() {
    if (top < 0) {
        printf("Stack underflow\n");
        exit(1);
    }
    return nodeStack[top--];
}

Node* peek() {
    if (top < 0) return NULL;
    return nodeStack[top];
}

// 判断是否为操作符
int isOperator(char c) {
    return c == '+' || c == '-' || c == '*' || c == '/';
}

// 获取操作符优先级
int precedence(char op) {
    if (op == '+' || op == '-') return 1;
    if (op == '*' || op == '/') return 2;
    return 0;
}

// 创建新节点
Node* createNode(char type, int value) {
    Node* node = (Node*)malloc(sizeof(Node));
    node->type = type;
    node->value = value;
    node->left = node->right = NULL;
    return node;
}

// 构建表达式树
void buildTreeFromInfix(char* expr) {
    int i = 0;
    char token;
    while ((token = expr[i++]) != '\0') {
        if (isspace(token)) continue;

        if (isdigit(token)) {
            int num = token - '0';
            while (isdigit(expr[i])) {
                num = num * 10 + (expr[i] - '0');
                i++;
            }
            push(createNode('n', num)); // 数字入栈
        }
        else if (isOperator(token)) {
            while (peek() && isOperator(peek()->type) &&
                precedence(peek()->value) >= precedence(token)) {
                Node* right = pop();
                Node* left = pop();
                Node* opNode = createNode('o', token);
                opNode->left = left;
                opNode->right = right;
                push(opNode);
            }
            // 当前操作符压栈
            push(createNode('o', token));
        }
    }

    // 处理栈中剩余的操作符
    while (top > 0) {
        Node* right = pop();
        Node* left = pop();
        Node* opNode = pop();
        opNode->left = left;
        opNode->right = right;
        push(opNode);
    }
}

// 计算表达式树
int evaluate(Node* root) {
    if (root->type == 'n')
        return root->value;

    int leftVal = evaluate(root->left);
    int rightVal = evaluate(root->right);

    switch (root->value) {
    case '+': return leftVal + rightVal;
    case '-': return leftVal - rightVal;
    case '*': return leftVal * rightVal;
    case '/':
        if (rightVal == 0) {
            printf("除零错误\n");
            exit(1);
        }
        return leftVal / rightVal;
    default: return 0;
    }
}

// 主函数
int main() {
    char expr[100];

    printf("请输入表达式: ");
    fgets(expr, sizeof(expr), stdin);
    expr[strcspn(expr, "\n")] = '\0'; // 去掉换行符

    buildTreeFromInfix(expr);

    Node* root = pop(); // 根节点
    int result = evaluate(root);

    printf("表达式计算结果为: %d\n", result);

    return 0;
}