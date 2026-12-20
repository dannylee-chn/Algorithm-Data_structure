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
#include<stdio.h>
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

#define MAXROW 10
#define MAXNUM (10*10)

typedef struct {
    int x,y;
}Cell;
typedef Cell Elemtype;

typedef struct{
    int mat[MAXROW][MAXROW];
    int row;
    Elemtype start;
    Elemtype end;
} Maze;

typedef struct Queue{
    int count;
    int front, tail;
    Elemtype entry[MAXNUM];
} Queue;

void append(Queue *q, Elemtype e) {
    q->entry[q->tail] = e;
    q->tail++;
    q->count++;
}

// 出队并取出队首：front 后移，count--
void serve_and_retrieve(Queue *q, Elemtype *e) {
    *e = q->entry[q->front];
    q->front++;
    q->count--;
}

// 判空
bool empty(Queue *q) {
    return q->count == 0;
}

int direc[4][2] = {{1,0},{0,-1},{-1,0},{0,1}};

bool visited[MAXROW][MAXROW];

//坐标不越界
bool legal_cell(int row, Elemtype cell) {
    return cell.x >= 0 && cell.x < row &&
           cell.y >= 0 && cell.y < row;
}

bool BFS(Maze*L,Queue*q) {
    append(q,L->start);
    visited[L->start.x][L->start.y]=true;

    while (!empty(q)) {
        Elemtype cell;
        serve_and_retrieve(q, &cell);
        if(cell.x == L->end.x && cell.y == L->end.y) {
            return true;
        }
        for(int i=0; i<4; i++){
            Elemtype neighbor_cell;
            neighbor_cell.x = cell.x + direc[i][0];
            neighbor_cell.y = cell.y + direc[i][1]; //计算邻居节点坐标
            if(legal_cell(L->row, neighbor_cell) && L->mat[neighbor_cell.x][neighbor_cell.y]==0 && visited[neighbor_cell.x][neighbor_cell.y]==false){
                //如果符合条件（坐标不越界，通路，未访问过），则入队且标记访问。
                append(q, neighbor_cell);
                visited[neighbor_cell.x][neighbor_cell.y] = true;
            }
        }
    }
    return false;
}

//DFS:深度优先遍历
//回溯法&剪枝；递归&栈
#include<stdio.h>
#define MAXROW 10

typedef struct {
    int x,y;
    int di;
}Cell2;
typedef Cell2 Elemtype2;

typedef struct {
    int maze[MAXROW][MAXROW];
    int row;
    Elemtype2 start;
    Elemtype2 end;
}Maze2;

typedef struct {
    Elemtype2*data;
    int top;
    int size;
}stack;

int direct[4][2]={{1,0},{0,-1},{-1,0},{0,1}};
bool visited2[MAXROW][MAXROW];

//栈操作
void initStack(stack*s,int size) {
    s->data=(Elemtype2*)malloc(sizeof(Elemtype2)*size);
    s->top=-1;
    s->size=size;
}

bool empty2(stack*s) {
    return s->top==-1;
}

void push(stack *s, Elemtype2 e) {
    s->data[++s->top] = e;
}

void pop(stack *s) {
    s->top--;
}

void top(stack *s, Elemtype2 *e) {
    *e = s->data[s->top];
}

void changeDirec(stack *s) {
    s->data[s->top].di++;
}

//cell是否合法
bool legal_cell2(int row, Elemtype2 cell) {
    return cell.x >= 0 && cell.x < row &&
           cell.y >= 0 && cell.y < row;
}

//栈：DFS
bool DFS4(Maze2 L,stack*ss) {
    push(ss,L.start);

    while (!empty2(ss)) {
        Elemtype2 cur_cell;
        top(ss,&cur_cell);

        if (cur_cell.di<=3) {
            int i=cur_cell.di;
            changeDirec(ss);

            Elemtype2 new_cell;
            new_cell.x = cur_cell.x + direc[i][0];
            new_cell.y = cur_cell.y + direc[i][1];
            new_cell.di = 0;

            if (legal_cell2(L.row, new_cell) &&L.maze[new_cell.x][new_cell.y] == 0 &&!visited[new_cell.x][new_cell.y]) {

                push(ss, new_cell);
                visited[new_cell.x][new_cell.y] = true;

                if (new_cell.x == L.end.x && new_cell.y == L.end.y) {
                    return true; // 找到出口
                }
            }
        }
        else {
            pop(ss); // 四个方向都试完，回溯
        }
    }
    return false;
}

void printTrace(stack *s) {
    for (int i = 0; i <= s->top; i++) {
        printf("(%d,%d) ", s->data[i].x, s->data[i].y);
    }
    printf("\n");
}

//递归实现DFS
bool DFS5(Maze2*L,Elemtype2 e) {
    if(e.x == L->end.x && e.y == L->end.y){
        return true;
    }
    for (int i = 0; i < 4; i++) { // 下、左、上、右
        Elemtype2 new_e;
        new_e.x = e.x + direc[i][0];
        new_e.y = e.y + direc[i][1];

        if (legal_cell2(L->row, new_e) &&
            L->maze[new_e.x][new_e.y] == 0 &&
            visited2[new_e.x][new_e.y] == false) {

            visited2[new_e.x][new_e.y] = true;

            if (DFS5(L, new_e) == true) {
                return true;
            }
            }
    }
    return false;
}

//5:解数独问题:区分迷宫遍历四个方向
bool islegal(char **board, int n, int x, int y, char num) {
    // 整列
    for (int i = 0; i < n; i++) {
        if (i != x && board[i][y] == num) return false;
    }
    // 整行
    for (int j = 0; j < n; j++) {
        if (j != y && board[x][j] == num) return false;
    }
    // 3x3 宫
    int sx = (x / 3) * 3;
    int sy = (y / 3) * 3;
    for (int i = sx; i < sx + 3; i++) {
        for (int j = sy; j < sy + 3; j++) {
            if ((i != x || j != y) && board[i][j] == num) return false;
        }
    }
    return true;
}

bool dfs(char **board, int n, int pos) {
    if (pos == n * n) return true; // 81格都填完

    int x = pos / n;
    int y = pos % n;

    if (board[x][y] != '.') {
        return dfs(board, n, pos + 1); // 已有数字，跳过
    }

    for (char c = '1'; c <= '9'; c++) {
        if (islegal(board, n, x, y, c)) {
            board[x][y] = c;
            if (dfs(board, n, pos + 1)) return true;//函数语意明确，返回bool，一路返回回去
            board[x][y] = '.'; // 回溯
        }
    }
    return false;
}

void solveSudoku(char **board, int boardSize, int *boardColSize) {
    dfs(board, boardSize, 0);
}

//6:分割回文串
//辅助判断函数写外面
bool isPalindrome(char *s, int l, int r) {
    while (l < r) {
        if (s[l] != s[r]) return false;
        l++;
        r--;
    }
    return true;
}

void dfs(char *s, int n, int start,char **path, int len,char ***ret, int *retSize, int **colSizes) {
    if (start == n) {
        ret[*retSize] = malloc(sizeof(char*) * len);
        for (int i = 0; i < len; i++) {
            int segLen = strlen(path[i]);
            ret[*retSize][i] = malloc(segLen + 1);
            strcpy(ret[*retSize][i], path[i]);
        }
        (*colSizes)[*retSize] = len;
        (*retSize)++;
        return;
    }

    for (int end = start; end < n; end++) {
        if (isPalindrome(s, start, end)) {
            int segLen = end - start + 1;
            char *seg = malloc(segLen + 1);
            strncpy(seg, s + start, segLen);
            seg[segLen] = '\0';

            path[len] = seg;
            dfs(s, n, end + 1, path, len + 1, ret, retSize, colSizes);
            free(seg);//回溯
        }
    }
}
