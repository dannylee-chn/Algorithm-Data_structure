/*12/26
 *数据结构
 *W6二分搜索
 *W7哈希表
 */

//---------------二分查找：存在or不存在-------------

//1:递归二分搜索
int recursive_binary_search(int*orderedArray,int l,int r,int target) {//在[l..r]的区间里寻找target
    if (l>r)return -1;//递归到底的情况

    int mid=l+(r-l)/2;
    if (orderedArray[mid]==target)return mid;//返回给父亲节点都要return
    if (orderedArray[mid]<target)return recursive_binary_search(orderedArray,mid+1,r,target);
    return recursive_binary_search(orderedArray,l,mid-1,target);
}

//2:非递归写法
int binary_search(int*orderedArray,int arraySize,int target) {
    int l=0;
    int r=arraySize-1;

    //循环维持循环不变量：在data[l...r]里寻找target【定义清楚循环不变量】-非递归
    while (l<=r) {//当前搜索的数组中还有元素
        int mid=l+(r-l)/2;
        if (orderedArray[mid]==target)return mid;
        if (orderedArray[mid]<target)l=mid+1;
        else r=mid-1;//需要else，不如递归写法的return
    }
    return -1;
}

//2':修改循环不变量：在data[l..r)中寻找target
int binary_search2(int*orderedArray,int arrSize,int target) {
    int l=0;
    int r=arrSize;
    while (l<r) {
        int mid=l+(r-l)/2;
        if (orderedArray[mid]==target)return mid;
        if (orderedArray[mid]<target)l=mid+1;
        else r=mid;
    }
    return -1;
}

//3:二分查找法变种
//-------------存在：比标准高的最低值-----------
//Ⅰ：upper：查找大于target的最小值
//循环不变量：在data[l...r]中寻找target，可能不存在，但一定有解
int upper(int*orderedArray,int arrSize,int target) {
    int l=0;
    int r=arrSize;
    while (l<r) {//*l<r不是l<=r一定有解，l=r时就是解
        int mid=l+(r-l)/2;
        if (orderedArray[mid]<=target)l=mid+1;
        else r=mid;
    }
    return l;
}

//Ⅱ:upper_ceil：存在元素返回最大索引，不存在元素返回upper（上取整）
//可复用upper实现
int ceil1(int*orderedArray,int arrSize,int target) {
    int index=upper(orderedArray,arrSize,target);
    if (index-1>=0&&orderedArray[index-1]==target)return index-1;
    return index;
}

// //循环不变量：在data[l...r]中寻找：❌：左边会不动，右边会越界
// int upper_ceil(int*orderedArray,int arrSize,int target) {
//     int l=0;
//     int r=arrSize;
//     while (l<r) {
//         int mid=l+(r-l)/2;
//         if (orderedArray[mid]==target)l=mid;
//         else if (orderedArray[mid]>target)r=mid;
//         else l=mid+1;
//     }
//     return l;
// }

//Ⅲ:lower_ceil:>=target的最小索引
//循环不变量：在data[l..r]中寻找
int lower_ceil(int*orderedArray,int arrSize,int target) {
    int l=0;
    int r=arrSize;
    while (l<r) {
        int mid=l+(r-l)/2;
        if (orderedArray[mid]>=target)r=mid;
        else if (orderedArray[mid]<target)l=mid+1;
    }
    return l;
}

//Ⅳ:lower：查找小<target的最大值索引
int lower(int*orderedArray,int arrSize,int target) {
    int l=-1;
    int r=arrSize-1;
    while (l<r) {
        int mid=l+(r-l+1)/2;
        if (orderedArray[mid]>=target)r=mid-1;
        else l=mid;
    }
    return l;
}


