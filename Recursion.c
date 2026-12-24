/*12/24 递归
 */

//1:数据结构是递归的
//单链表结构
//搜索链表并逆序打印数值

#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>

typedef struct Node {
    int val;
    struct Node*next;
}Node;

void inverse_print(Node*node) {
    if (node==NULL) {
        return;
    }
    inverse_print(node->next);
    printf("%d ",node->val);
}

//非递归斐波那契
int fibonnaci(int n) {
    int last_but_one;
    int last_value;
    int current;
    if (n<=0)return 0;
    else if (n==1)return 1;
    else {
        last_value=1;
        last_but_one=0;
        for (int i=2;i<=n;i++) {
            current=last_but_one+last_value;
            last_but_one=last_value;
            last_value=current;
        }
        return current;
    }
}

//2:问题解法是递归的
//汉诺塔问题
void hanoi(int n, char src, char dst, char temp) {
    if (n == 1) {
        printf("%c->%c\n", src, dst);   // 只剩一个盘子，直接移动
        return;
    }
    hanoi(n - 1, src, temp, dst);       // 1. n-1 个盘子: src -> temp (借助 dst)
    printf("%c->%c\n", src, dst);       // 2. 第 n 个盘子: src -> dst
    hanoi(n - 1, temp, dst, src);       // 3. n-1 个盘子: temp -> dst (借助 src)
}

//复习回溯法：
//1:子集和枚举
void subsetK(int n,int k,int sum,int depth,int*count) {
    if (depth==n) {
        if (sum==k) {
            (*count)++;
        }
        return;
    }
    subsetK(n,k,sum,depth+1,count);
    subsetK(n,k,sum+depth+1,depth+1,count);
}

//2:排列:给n个数，用递归求解其所有的全排列数
void dfs(int*arr,int n,int depth,int*count) {
    if (depth==n+1) {
        (*count)++;
        return;
    }
    for (int i=1;i<=n-depth+1;i++) {
        dfs(arr,n,depth+1,count);
    }
}

//改进：打印数
#define MAX_SIZE 20
bool visited[MAX_SIZE];
void dfs2(int*arr,int n,int depth,int*path,int**res,int*count) {
    if (depth==n) {
        res[*count]=malloc(sizeof(int)*n);
        for (int i=0;i<n;i++) {
            res[*count][i]=path[i];
        }
        (*count)++;
        return;
    }
    for (int i=0;i<n;i++) {
        if (visited[i])continue;
        visited[i]=true;
        path[depth]=arr[i];
        dfs2(arr,n,depth+1,path,res,count);
        visited[i]=0;
    }
}



