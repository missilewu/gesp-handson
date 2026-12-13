#include <iostream>
#include <vector>
#include <queue>
#include <cstring>
using namespace std;

const int MAXN = 1005;          // 最大节点数量
vector<int> adj[MAXN];          // 邻接表，adj[u]保存u所有能到达的后继节点
int id[MAXN];                   // id[i]：节点i的入度(in-degree)
int od[MAXN];                   // od[i]：节点i的出度(out-degree)
bool vis[MAXN];                 // BFS访问标记数组，只标记真正可达的点
int n, m;                       // n个节点，m条边

/**
 * @brief  删除编号为ban的节点后，判断图中是否还存在：合法起点 -> 合法终点 的路径
 * @param  ban 本次要删除/禁用的节点编号
 * @return true  删ban之后，仍然存在合法起点到合法终点的路径
 *         false 删ban之后，不存在合法起点到合法终点的路径，ban是必经点
 *
 * 定义回顾：
 * 合法起点：入度 id[i] == 0
 * 合法终点：出度 od[i] == 0
 */
bool hasPath(int ban) {
    memset(vis, 0, sizeof(vis));    // 清空BFS访问标记，初始全部不可达
    queue<int> q;                   // BFS队列

    // 第一步：寻找所有合法起点，排除被删除的ban节点，加入BFS队列
    for (int i = 1; i <= n; i++) {
        // i不是被删除节点，并且i是入度为0的合法起点
        if (i != ban && !id[i]) {
            vis[i] = true;          // 标记为可达
            q.push(i);
        }
    }

    // 第二步：BFS遍历整个图，不能访问ban节点
    while (!q.empty()) {
        int f = q.front();          // 取出队首节点
        q.pop();

        // 遍历f所有邻接后继节点
        for (int x : adj[f]) {
            // x不能是被删除ban节点，并且x还没有被访问过
            if (x != ban && !vis[x]) {
                vis[x] = true;
                q.push(x);
            }
        }
    }

    // 第三步：遍历全部节点，检查是否存在【出度为0的终点】并且被BFS可达
    for (int i = 1; i <= n; i++) {
        if (!od[i] && vis[i]) {
            // 找到可达的合法终点，说明删ban之后仍存在路径
            return true;
        }
    }

    // 没有找到任何可达的合法终点，不存在起点到终点路径
    return false;
}

int main() {
    // 读入节点数、边数
    cin >> n >> m;

    // 构建邻接表，初始化入度、出度数组
    for (int i = 0; i < m; i++) {
        int u, v;
        cin >> u >> v;
        adj[u].push_back(v);    // 添加边 u -> v
        od[u]++;                // u的出度+1
        id[v]++;                // v的入度+1
    }

    vector<int> ans;    // 保存所有必经点答案

    // 枚举每一个节点u，依次尝试删除u，判断u是否为必经点
    for (int u = 1; u <= n; u++) {
        // !hasPath(u)：删除u之后不存在起点到终点路径，则u是必经点
        if (!hasPath(u)) {
            ans.push_back(u);
        }
    }

    // 输出答案
    cout << ans.size() << endl;
    for (int i = 0; i < ans.size(); i++) {
        if (i > 0) cout << " ";
        cout << ans[i];
    }
    if (!ans.empty()) cout << endl;

    return 0;
}

