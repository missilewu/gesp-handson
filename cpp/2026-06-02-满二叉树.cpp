#include <iostream>
using namespace std;

// 定义最大节点数，防止数组越界
const int MAX_N = 100005;

// 存储二叉树的结构：lnode 存左儿子编号，rnode 存右儿子编号
int lnode[MAX_N];
int rnode[MAX_N];

// 存储以当前节点为根的子树的高度。
// 如果该子树不是满二叉树，则其高度值无意义（代码中未显式赋值为-1，但不影响判断）
int height[MAX_N]; 

// 全局计数器，用于统计整棵树中满二叉树的总数
int ans = 0;

/**
 * 深度优先搜索（树形DP）
 * @param u 当前正在处理的节点编号
 * @return bool 返回以 u 为根的子树是否是满二叉树
 */
bool dfs(int u) {
    // 获取当前节点的左右儿子
    int l = lnode[u];
    int r = rnode[u]; 

    // 情况1：叶子节点（左右儿子都不存在）
    // 叶子节点天然是满二叉树，高度定义为 0
    if(l == 0 && r == 0) {
        height[u] = 0;
        ans++;          // 发现一个满二叉树，计数器加1
        return true;    // 返回 true 表示它是满二叉树
    }
    
    // 情况2：只有一个儿子（左儿子或右儿子有一个为0）
    // 根据满二叉树定义，度为1的节点绝对不可能是满二叉树
    if((l == 0 && r != 0) || (l != 0 && r == 0)) {
        // 【巧妙写法】：因为 l 和 r 中必有一个是 0，所以 l + r 刚好等于那个非0的儿子编号
        int child = l + r;
        dfs(child);     // 虽然当前节点不是满二叉树，但必须继续向下递归，
                        // 否则它的子树里可能包含的满二叉树就会被漏掉（防止过早剪枝）
        return false;   // 返回 false 表示当前节点不是满二叉树
    }

    // 情况3：有两个儿子
    // 必须先递归处理左右子树，获取它们的状态（自底向上）
    bool lfull = dfs(l);
    bool rfull = dfs(r);    

    // 获取左右子树的高度（此时子树已经计算完毕，可以直接读取）
    int lheight = height[l];
    int rheight = height[r];

    // 核心判断：当前节点是满二叉树的条件
    // 1. 左子树是满二叉树 (lfull == true)
    // 2. 右子树是满二叉树 (rful == true)
    // 3. 左右子树的高度必须严格相等 (lheight == rheight)
    if(lfull && rfull && lheight == rheight) {
        height[u] = lheight + 1; // 更新当前节点的高度为子树高度 + 1
        ans++;                 // 发现一个满二叉树，计数器加1
        return true;           // 返回 true
    }

    // 如果上述条件不满足（例如左右高度不等，或子树本身不是满二叉树）
    return false; 
}

int main() {
    // 优化输入输出效率，防止大数据量下超时
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int n;
    cin >> n;
    
    // 读入 n 个节点的左右儿子信息
    for(int i = 1; i <= n; i++) {
        cin >> lnode[i] >> rnode[i];
    }

    // 题目保证根节点为 1，从根节点开始深度优先搜索
    dfs(1);

    // 输出最终统计的满二叉树数量
    cout << ans << endl;

    // 【注意】：原题通常只要求输出 ans。
    // 下面这段打印 height 数组的代码仅用于本地调试，提交到 OJ 时建议注释掉或删除
    
    for(int i = 1; i <= n; i++) {
        cout << height[i] << " ";
    }
    

    return 0;
}