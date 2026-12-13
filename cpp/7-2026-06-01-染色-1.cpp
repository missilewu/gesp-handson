#include <iostream>
#include <vector>
#include <queue>
using namespace std;

// 处理单组测试数据
// 核心思路：题目保证每个结点度数均为2，因此图由若干互不相交的环组成
// 通过BFS统计每个连通分量的结点数（等价于环的长度）
// 存在奇环则最少需要3种颜色，全为偶环则只需要2种颜色
void solve() {
	int n;
	cin >> n;

	// adj：邻接表存储无向图，结点编号1~n
	vector<vector<int>> adj(n + 1);
	// visited：标记结点是否已被访问，避免重复遍历同一连通分量
	vector<bool> visited(n + 1, false);

	// 读入n条边，构建邻接表
	for (int i = 1; i <= n; ++i) {
		int u, v;
		cin >> u >> v;
		// 无向图：双向添加边
		adj[u].push_back(v);
		adj[v].push_back(u);
	}

	bool hasOddCycle = false; // 标记图中是否存在奇环

	// 遍历所有结点，找出每个未访问的连通分量
	for (int i = 1; i <= n; ++i) {
		if (visited[i]) continue; // 已访问过的结点跳过

		int nodeCnt = 0;       // 统计当前连通分量的结点总数
		queue<int> q;          // BFS队列
		visited[i] = true;         // 标记起点已访问
		q.push(i);             // 起点入队

		// BFS遍历整个连通分量
		while (!q.empty()) {
			int u = q.front();
			q.pop();
			nodeCnt++; // 出队时计数+1

			// 遍历当前结点的所有邻居
			for (int v : adj[u]) {
				if (!visited[v]) {      // 邻居未访问
					visited[v] = true;  // 标记已访问（入队时标记，避免重复入队）
					q.push(v);      // 加入队列
				}
			}
		}

		// 连通分量结点数为奇数 → 对应奇环
		if (nodeCnt % 2 == 1) {
			hasOddCycle = true;
			break; // 找到一个奇环即可，无需继续遍历
		}
	}

	// 输出结果：奇环输出3，全偶环输出2
	cout << (hasOddCycle ? 3 : 2) << '\n';
}

int main() {
	// 关闭cin与stdio同步、解绑cin与cout，大幅提升输入输出速度
	ios::sync_with_stdio(false);
	cin.tie(nullptr);

	int t;
	cin >> t;
	// 处理多组测试数据
	while (t--) {
		solve();
	}
	return 0;
}

