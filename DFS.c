/*12/14，12/15数据结构
 *关于回溯法，递归，BFS,DFS的学习
 *遍历式回溯递归（DFS）：递归终止条件：决策做完了（或中途剪枝）；还没到底：枚举当前层所有选择or回溯
 *回溯法：DFS发现已不满足求解条件时，就“回溯”
 */

#include <stdlib.h>
//1:子集合枚举：{1,2,3…n}构成的集合，求所有满足集合元素是k的子集和，返回sum
//递归函数语意：返回从当前状态出发能找到的方案数
//返回式分治 + 剪枝
int SubSetK(int n,int depth,int sum,int k) {
    //剪枝
    if (sum>k)return 0;
    //递归终止条件
    if (sum==k)return 1;
    if (n==depth)return 0;

    return SubSetK(n,depth+1,sum+(depth+1),k)+SubSetK(n,depth+1,sum,k);
}

//维护结构体写法
#define MAX_SIZE 20
typedef struct {
    int n_result;
    int aset[MAX_SIZE];
    int n_size;
    int K;
}SubSetK2;

//初始化集合
void init(SubSetK2*subsetk) {
    subsetk->n_size=6;
    subsetk->n_result=0;
    subsetk->K=6;
    for (int i=0;i<subsetk->n_size;i++) {
        subsetk->aset[i]=i+1;
    }
}

void DFS(SubSetK2*subsetk,int cur_dep,int cur_sum) {
    if (cur_dep==subsetk->n_size) {
        if (cur_sum==subsetk->K) {
            subsetk->n_result++;
        }
        return;
    }
    DFS(subsetk,cur_dep+1,cur_sum+(subsetk->aset[cur_dep]));//放入aset[cur_dep]
    DFS(subsetk,cur_dep+1,cur_sum);//不放入aset[cur_dep]
}

//2:排列：给n个数，用递归求解其所有的全排列数
//递归函数：返回当前深度
void permutation(int n,int dep,int*count) {
    if (dep==n) {
        (*count)++;
        return;
    }
    for (int i=0;i<dep+1;i++) {
       permutation(n,dep+1,count);
    }
}

//维护结构体写法
#define MaxArraySize 10

typedef struct {
    int n_size;
    int n_result;
}Permutation;

void DFS2(Permutation*permutation,int n) {
    if (n>permutation->n_size) {
        permutation->n_result++;
        return;
    }
    for (int z=0;z<n;z++) {
        DFS2(permutation,n+1);
    }
}

//3:八皇后问题:如何放置8枚棋子，使得任意两个棋子不出现在同一直线上，返回一共有多少种方法
//回溯撤销：下一行都不满足条件
#include <stdbool.h>

#define N 8

int board[N][N];   // 棋盘：0空，1皇后
int count = 0;     // 解的个数

// 检查在 (row, col) 放皇后是否合法
bool canPlace(int row, int col) {
    // 1. 检查同一列
    for (int i = 0; i < row; i++) {
        if (board[i][col]) return false;
    }
    // 2. 检查左上对角线
    for (int i = row - 1, j = col - 1; i >= 0 && j >= 0; i--, j--) {
        if (board[i][j]) return false;
    }
    // 3. 检查右上对角线
    for (int i = row - 1, j = col + 1; i >= 0 && j < N; i--, j++) {
        if (board[i][j]) return false;
    }
    return true;
}

//递归函数
void eightQueen(int row, int n, int *count2) {
    // 终止条件：所有行都放完了，找到一种解
    if (row == n) {
        (*count2)++;
        return;
    }
    for (int col = 0; col < n; col++) {
        if (canPlace(row, col)) {
            // 做选择：放下皇后，留下“痕迹”
            board[row][col] = 1;
            // 继续下一行
            eightQueen(row + 1, n, count2);
            // 回溯：擦掉痕迹，让当前行试下一列时不受影响
            board[row][col] = 0;
        }
    }
}

//维护结构体
#include <stdio.h>
#define MAXSIZE 10

typedef struct EightQueen {
    int pos[MAXSIZE];   // pos[i] = 第 i 行皇后所在的列
    int n_size;         // 皇后数量 n
    int n_result;       // 解的个数
} EightQueen;

// 初始化
bool init2(EightQueen *queen) {
    queen->n_size = 8;      // 8 皇后
    queen->n_result = 0;
    for (int i = 0; i < MAXSIZE; i++)
        queen->pos[i] = -1;
    return true;
}

// 判断 (row, cur_col) 能否放皇后
bool canplace(EightQueen *queen, int row, int cur_col) {
    for (int z = 0; z < row; z++) {
        int pos_z = queen->pos[z];
        if (pos_z == cur_col ||                       // 同列
            row - z == cur_col - pos_z ||             // 主对角线
            row - z == pos_z - cur_col)               // 副对角线
                return false;
    }
    return true;
}

// 递归回溯
void DFS3(EightQueen *queen, int row) {
    // 到底：所有行都放完
    if (row == queen->n_size) {
        queen->n_result++;
        for (int z = 0; z < queen->n_size; z++)
            printf("%d ", queen->pos[z]);
        printf("\n");
        return;
    }
    // 当前行尝试每一列
    for (int z = 0; z < queen->n_size; z++) {
        if (canplace(queen, row, z)) {
            queen->pos[row] = z;        // 放
            DFS3(queen, row + 1);        // 下一行
            queen->pos[row] = -1;       // 回溯撤销
        }
    }
}

//4：DFS,BFS求解迷宫问题：实现方法：队列，栈/递归
//迷宫：从S节点开始如何找到G节点

//BFS：队列实现：起点入队 → 取队头出队 → 找它的合法邻居入队(按照规则)→ 每个格子只访问一次。
#define MAX_MAZE_SIZE 10
int maze[MAX_MAZE_SIZE][MAX_MAZE_SIZE];
int visited[MAX_MAZE_SIZE][MAX_MAZE_SIZE]={0};

typedef struct {
    int front;
    int tail;
    int size;
    int*arr;
}Queue;

void BFS() {
    Queue q;
    q.arr = malloc(sizeof(int) * MAX_MAZE_SIZE * MAX_MAZE_SIZE);
    q.front = 0;
    q.tail = 0;

    // 起点入队
    q.arr[q.tail++] = 0;   // 编码 (0,0) = 0*MAX + 0
    visited[0][0] = 1;

    int dx[4] = {-1, 1, 0, 0};
    int dy[4] = {0, 0, -1, 1};

    while (q.front < q.tail) {
        int code = q.arr[q.front++];       // 出队
        int x = code / MAX_MAZE_SIZE;
        int y = code % MAX_MAZE_SIZE;

        if (x == MAX_MAZE_SIZE - 1 && y == MAX_MAZE_SIZE - 1) {
            printf("found\n");
            return;                        // 到达终点
        }

        for (int d = 0; d < 4; d++) {
            int nx = x + dx[d];
            int ny = y + dy[d];

            if (nx >= 0 && nx < MAX_MAZE_SIZE &&
                ny >= 0 && ny < MAX_MAZE_SIZE &&
                maze[nx][ny] == 0 && !visited[nx][ny]) {
                visited[nx][ny] = 1;       // 入队时立刻标记
                q.arr[q.tail++] = nx * MAX_MAZE_SIZE + ny;
                }
        }
    }
}

