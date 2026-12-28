//#include <stdio.h>
//#include <stdlib.h>
//#include <string.h>
//
////改写栈求解迷宫的算法，求所有路径和最短路径
//#define MAX 100
//#define INF 9999
//
//typedef struct {
//    int x, y;
//} Point;
//
//typedef struct {
//    Point path[MAX];
//    int top;
//} Stack;
//
//// 迷宫大小（可根据需要修改）
//int maze[5][5] = {
//    {0, 1, 0, 0, 0},
//    {0, 1, 0, 1, 0},
//    {0, 0, 0, 1, 0},
//    {1, 1, 0, 1, 0},
//    {0, 0, 0, 0, 0}
//};
//
//int m = 5, n = 5;
//int visited[5][5];
//
//// 四个方向：上、下、左、右
//int dir[4][2] = { {-1,0},{1,0},{0,-1},{0,1} };
//
//Stack currentPath;
//Stack allPaths[MAX];
//int pathCount = 0;
//
//Stack shortestPath;
//int shortestLen = INF;
//
//// 初始化栈
//void initStack(Stack* s) {
//    s->top = -1;
//}
//
//void push(Stack* s, Point p) {
//    s->path[++(s->top)] = p;
//}
//
//void pop(Stack* s) {
//    if (s->top >= 0)
//        s->top--;
//}
//
//Point top(Stack* s) {
//    return s->path[s->top];
//}
//
//// 拷贝路径
//void copyStack(Stack* src, Stack* dest) {
//    dest->top = src->top;
//    for (int i = 0; i <= src->top; i++) {
//        dest->path[i] = src->path[i];
//    }
//}
//
//// DFS回溯 + 栈记录路径
//void dfs(int x, int y) {
//    if (x < 0 || x >= m || y < 0 || y >= n || maze[x][y] == 1 || visited[x][y])
//        return;
//
//    Point p = { x, y };
//    push(&currentPath, p);
//    visited[x][y] = 1;
//
//    // 到达终点
//    if (x == m - 1 && y == n - 1) {
//        // 保存路径
//        copyStack(&currentPath, &allPaths[pathCount++]);
//
//        // 更新最短路径
//        if (currentPath.top + 1 < shortestLen) {
//            shortestLen = currentPath.top + 1;
//            copyStack(&currentPath, &shortestPath);
//        }
//    }
//    else {
//        // 遍历四个方向
//        for (int i = 0; i < 4; i++) {
//            int nx = x + dir[i][0];
//            int ny = y + dir[i][1];
//            dfs(nx, ny);
//        }
//    }
//
//    // 回溯
//    visited[x][y] = 0;
//    pop(&currentPath);
//}
//
//void printPath(Stack* s) {
//    for (int i = 0; i <= s->top; i++) {
//        printf("(%d,%d)", s->path[i].x, s->path[i].y);
//        if (i != s->top) printf(" -> ");
//    }
//    printf("\n");
//}
//
//int main() {
//    initStack(&currentPath);
//    dfs(0, 0);
//
//    printf("所有可行路径：\n");
//    for (int i = 0; i < pathCount; i++) {
//        printf("路径 %d: ", i + 1);
//        printPath(&allPaths[i]);
//    }
//
//    printf("\n最短路径（长度=%d）：\n", shortestLen);
//    printPath(&shortestPath);
//
//    return 0;
//}
//#include <stdio.h>
//#include <stdlib.h>
//#include <string.h>
//
//#define MAX 100
//#define INF 9999
//
//typedef struct {
//    int x, y;
//} Point;
//
//typedef struct {
//    Point path[MAX];
//    int top;
//} Stack;
//
//// 迷宫大小（可根据需要修改）
//int maze[5][5] = {
//    {0, 1, 0, 0, 0},
//    {0, 1, 0, 1, 0},
//    {0, 0, 0, 1, 0},
//    {1, 1, 0, 1, 0},
//    {0, 0, 0, 0, 0}
//};
//
//int m = 5, n = 5;
//int visited[5][5];
//
//// 四个方向：上、下、左、右
//int dir[4][2] = { {-1,0},{1,0},{0,-1},{0,1} };
//
//Stack currentPath;
//Stack allPaths[MAX];
//int pathCount = 0;
//
//Stack shortestPath;
//int shortestLen = INF;
//
//// 初始化栈
//void initStack(Stack* s) {
//    s->top = -1;
//}
//
//void push(Stack* s, Point p) {
//    s->path[++(s->top)] = p;
//}
//
//void pop(Stack* s) {
//    if (s->top >= 0)
//        s->top--;
//}
//
//Point top(Stack* s) {
//    return s->path[s->top];
//}
//
//// 拷贝路径
//void copyStack(Stack* src, Stack* dest) {
//    dest->top = src->top;
//    for (int i = 0; i <= src->top; i++) {
//        dest->path[i] = src->path[i];
//    }
//}
//
//// DFS回溯 + 栈记录路径
//void dfs(int x, int y) {
//    if (x < 0 || x >= m || y < 0 || y >= n || maze[x][y] == 1 || visited[x][y])
//        return;
//
//    Point p = { x, y };
//    push(&currentPath, p);
//    visited[x][y] = 1;
//
//    // 到达终点
//    if (x == m - 1 && y == n - 1) {
//        // 保存路径
//        copyStack(&currentPath, &allPaths[pathCount++]);
//
//        // 更新最短路径
//        if (currentPath.top + 1 < shortestLen) {
//            shortestLen = currentPath.top + 1;
//            copyStack(&currentPath, &shortestPath);
//        }
//    }
//    else {
//        // 遍历四个方向
//        for (int i = 0; i < 4; i++) {
//            int nx = x + dir[i][0];
//            int ny = y + dir[i][1];
//            dfs(nx, ny);
//        }
//    }
//
//    // 回溯
//    visited[x][y] = 0;
//    pop(&currentPath);
//}
//
//void printPath(Stack* s) {
//    for (int i = 0; i <= s->top; i++) {
//        printf("(%d,%d)", s->path[i].x, s->path[i].y);
//        if (i != s->top) printf(" -> ");
//    }
//    printf("\n");
//}
//
//int main() {
//    initStack(&currentPath);
//    dfs(0, 0);
//
//    printf("所有可行路径：\n");
//    for (int i = 0; i < pathCount; i++) {
//        printf("路径 %d: ", i + 1);
//        printPath(&allPaths[i]);
//    }
//
//    printf("\n最短路径（长度=%d）：\n", shortestLen);
//    printPath(&shortestPath);
//
//    return 0;
//}
