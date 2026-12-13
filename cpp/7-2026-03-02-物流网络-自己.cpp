#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
// 无穷大设置为1e18，避免溢出（5000条边，每条1e9，总和5e12）
const ll INF = 1e18;
// 边的结构体
struct Edge {
    int u, v;    // 两个端点
    ll w, b;     // 运输费用、景观评分
    // 按景观评分从小到大排序
    bool operator<(const Edge& other) const {
		if (b != other.b) return b < other.b; // 主键：景观分升序 
		return w < other.w; // 次键：费用升序（正确性必需，保证同分中 w 最大者最后枚举）
    }
};
int main() {
    // 加速输入输出
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m;
    cin >> n >> m;
    // 特判：起点和终点是同一个城市，费用为0
    // 提前剪枝，没有这个判断，也可以得到正确的结果 
    if (n == 1) {
        cout << 0 << endl;
        return 0;
    }
    vector<Edge> edges(m);
    for (int i = 0; i < m; i++) {
        cin >> edges[i].u >> edges[i].v >> edges[i].w >> edges[i].b;
    }
    // 按景观评分从小到大排序边
    sort(edges.begin(), edges.end());
    
    // 邻接表：存储当前已加入的边
    vector<vector<pair<int, ll>>> adj(n + 1);
    // dist1: 从1出发的最短路径；
    vector<ll> dist1(n + 1, INF);
    // distn: 从n出发的最短路径
    vector<ll> distn(n + 1, INF);
    
    dist1[1] = 0;
    distn[n] = 0;
    
    // 小顶堆，用于Dijkstra增量更新
    priority_queue<pair<ll, int>, vector<pair<ll, int>>, greater<pair<ll, int>>> pq1, pqn;
    ll ans = INF;
    // 逐条加入边
    for (int i = 0; i < m; i++) {
        int u = edges[i].u;
        int v = edges[i].v;
        ll w = edges[i].w;

        // ========== 步骤1：计算当前边作为免费边的候选费用 ==========
        // 路径：1 -> ... -> u -> v -> ... -> n，免掉u-v的费用
        if (dist1[u] != INF && distn[v] != INF) {
            ans = min(ans, dist1[u] + distn[v]);
        }

        // 路径：1 -> ... -> v -> u -> ... -> n，无向边反过来也可以
        if (dist1[v] != INF && distn[u] != INF) {
            ans = min(ans, dist1[v] + distn[u]);
        }

        // ========== 步骤2：把当前边加入邻接表 ==========
        adj[u].emplace_back(v, w);
        adj[v].emplace_back(u, w);

        // ========== 步骤3：增量更新从1出发的最短路径 ==========
        // 用新边尝试松弛两个端点
        if (dist1[v] > dist1[u] + w) {
            dist1[v] = dist1[u] + w;
            pq1.emplace(dist1[v], v);
        }
        if (dist1[u] > dist1[v] + w) {
            dist1[u] = dist1[v] + w;
            pq1.emplace(dist1[u], u);
        }

        // Dijkstra标准松弛过程，把堆中全部待处理状态处理完毕，是本增量实现的正常写法
        while (!pq1.empty()) {
            ll d = pq1.top().first;
            int x = pq1.top().second;
            pq1.pop();

            if (d > dist1[x]) continue; // 过时的状态，跳过

            for (auto &edge : adj[x]) {
            	int y = edge.first;
            	ll ww = edge.second; // 使用long long，避免数值截断
                if (dist1[y] > d + ww) {
                    dist1[y] = d + ww;
                    pq1.emplace(dist1[y], y);
                }
            }
        }
        // ========== 步骤4：增量更新从n出发的最短路径 ==========
        if (distn[v] > distn[u] + w) {
            distn[v] = distn[u] + w;
            pqn.emplace(distn[v], v);
        }
        if (distn[u] > distn[v] + w) {
            distn[u] = distn[v] + w;
            pqn.emplace(distn[u], u);
        }
        while (!pqn.empty()) {
            ll d = pqn.top().first;
            int x = pqn.top().second;
            pqn.pop();
            if (d > distn[x]) continue;
            for (auto &edge : adj[x]) {
            	int y = edge.first;
				ll ww = edge.second; // 使用long long，避免数值截断
                if (distn[y] > d + ww) {
                    distn[y] = d + ww;
                    pqn.emplace(distn[y], y);
                }
            }
        }
    }
    // 输出结果
    if (ans == INF) {
        cout << -1 << endl;
    } else {
        cout << ans << endl;
    }
    return 0;
}
