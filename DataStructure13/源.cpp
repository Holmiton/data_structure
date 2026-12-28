#include <stdio.h>
#include <stdlib.h>

// 二叉树节点结构
typedef struct TreeNode {
    char data;
    struct TreeNode* left;
    struct TreeNode* right;
} TreeNode;

// 栈结构用于非递归遍历
typedef struct Stack {
    TreeNode** data;  // 存储树节点指针的数组
    int top;
    int capacity;
} Stack;

// 队列结构用于层次遍历
typedef struct Queue {
    TreeNode** data;  // 存储树节点指针的数组
    int front;
    int rear;
    int capacity;
} Queue;

// 创建新节点
TreeNode* createNode(char data) {
    TreeNode* newNode = (TreeNode*)malloc(sizeof(TreeNode));
    newNode->data = data;
    newNode->left = NULL;
    newNode->right = NULL;
    return newNode;
}

// 栈操作
Stack* createStack(int capacity) {
    Stack* stack = (Stack*)malloc(sizeof(Stack));
    stack->data = (TreeNode**)malloc(capacity * sizeof(TreeNode*));
    stack->top = -1;
    stack->capacity = capacity;
    return stack;
}

int isStackEmpty(Stack* stack) {
    return stack->top == -1;
}

int isStackFull(Stack* stack) {
    return stack->top == stack->capacity - 1;
}

void push(Stack* stack, TreeNode* node) {
    if (isStackFull(stack)) {
        printf("Stack overflow\n");
        return;
    }
    stack->data[++stack->top] = node;
}

TreeNode* pop(Stack* stack) {
    if (isStackEmpty(stack)) {
        printf("Stack underflow\n");
        return NULL;
    }
    return stack->data[stack->top--];
}

TreeNode* peek(Stack* stack) {
    if (isStackEmpty(stack)) {
        return NULL;
    }
    return stack->data[stack->top];
}

// 队列操作
Queue* createQueue(int capacity) {
    Queue* queue = (Queue*)malloc(sizeof(Queue));
    queue->data = (TreeNode**)malloc(capacity * sizeof(TreeNode*));
    queue->front = queue->rear = -1;
    queue->capacity = capacity;
    return queue;
}

int isQueueEmpty(Queue* queue) {
    return queue->front == -1;
}

int isQueueFull(Queue* queue) {
    return (queue->rear + 1) % queue->capacity == queue->front;
}

void enqueue(Queue* queue, TreeNode* node) {
    if (isQueueFull(queue)) {
        printf("Queue is full\n");
        return;
    }
    if (isQueueEmpty(queue)) {
        queue->front = queue->rear = 0;
    }
    else {
        queue->rear = (queue->rear + 1) % queue->capacity;
    }
    queue->data[queue->rear] = node;
}

TreeNode* dequeue(Queue* queue) {
    if (isQueueEmpty(queue)) {
        printf("Queue is empty\n");
        return NULL;
    }
    TreeNode* node = queue->data[queue->front];
    if (queue->front == queue->rear) {
        queue->front = queue->rear = -1;
    }
    else {
        queue->front = (queue->front + 1) % queue->capacity;
    }
    return node;
}

// 递归先序遍历
void preOrderRecursive(TreeNode* root) {
    if (root != NULL) {
        printf("%c ", root->data);
        preOrderRecursive(root->left);
        preOrderRecursive(root->right);
    }
}

// 非递归先序遍历
void preOrderNonRecursive(TreeNode* root) {
    if (root == NULL) return;

    Stack* stack = createStack(100);
    push(stack, root);

    while (!isStackEmpty(stack)) {
        TreeNode* node = pop(stack);
        printf("%c ", node->data);

        // 先压入右子树，再压入左子树，这样左子树会先被处理
        if (node->right != NULL) {
            push(stack, node->right);
        }
        if (node->left != NULL) {
            push(stack, node->left);
        }
    }
    free(stack->data);
    free(stack);
}

// 递归中序遍历
void inOrderRecursive(TreeNode* root) {
    if (root != NULL) {
        inOrderRecursive(root->left);
        printf("%c ", root->data);
        inOrderRecursive(root->right);
    }
}

// 非递归中序遍历
void inOrderNonRecursive(TreeNode* root) {
    Stack* stack = createStack(100);
    TreeNode* current = root;

    while (current != NULL || !isStackEmpty(stack)) {
        // 一直向左并将沿途节点压入堆栈
        while (current != NULL) {
            push(stack, current);
            current = current->left;
        }

        // 当前节点为空时弹出堆栈顶节点并处理
        current = pop(stack);
        printf("%c ", current->data);

        // 转向右子树
        current = current->right;
    }
    free(stack->data);
    free(stack);
}

// 递归后序遍历
void postOrderRecursive(TreeNode* root) {
    if (root != NULL) {
        postOrderRecursive(root->left);
        postOrderRecursive(root->right);
        printf("%c ", root->data);
    }
}

// 非递归后序遍历
void postOrderNonRecursive(TreeNode* root) {
    if (root == NULL) return;

    Stack* stack1 = createStack(100);
    Stack* stack2 = createStack(100);
    push(stack1, root);

    while (!isStackEmpty(stack1)) {
        TreeNode* node = pop(stack1);
        push(stack2, node);

        if (node->left != NULL) {
            push(stack1, node->left);
        }
        if (node->right != NULL) {
            push(stack1, node->right);
        }
    }

    while (!isStackEmpty(stack2)) {
        printf("%c ", pop(stack2)->data);
    }

    free(stack1->data);
    free(stack1);
    free(stack2->data);
    free(stack2);
}

// 层次遍历
void levelOrder(TreeNode* root) {
    if (root == NULL) return;

    Queue* queue = createQueue(100);
    enqueue(queue, root);

    while (!isQueueEmpty(queue)) {
        TreeNode* node = dequeue(queue);
        printf("%c ", node->data);

        if (node->left != NULL) {
            enqueue(queue, node->left);
        }
        if (node->right != NULL) {
            enqueue(queue, node->right);
        }
    }
    free(queue->data);
    free(queue);
}

// 构建示例二叉树
/*
        A
       / \
      B   C
     / \   \
    D   E   F
       /
      G
*/
TreeNode* buildSampleTree() {
    TreeNode* root = createNode('A');
    root->left = createNode('B');
    root->right = createNode('C');
    root->left->left = createNode('D');
    root->left->right = createNode('E');
    root->right->right = createNode('F');
    root->left->right->left = createNode('G');
    return root;
}

int main_() {
    // 构建二叉树
    TreeNode* root = buildSampleTree();

    printf("递归先序遍历: ");
    preOrderRecursive(root);
    printf("\n");

    printf("非递归先序遍历: ");
    preOrderNonRecursive(root);
    printf("\n");

    printf("递归中序遍历: ");
    inOrderRecursive(root);
    printf("\n");

    printf("非递归中序遍历: ");
    inOrderNonRecursive(root);
    printf("\n");

    printf("递归后序遍历: ");
    postOrderRecursive(root);
    printf("\n");

    printf("非递归后序遍历: ");
    postOrderNonRecursive(root);
    printf("\n");

    printf("层次遍历: ");
    levelOrder(root);
    printf("\n");

    return 0;
}