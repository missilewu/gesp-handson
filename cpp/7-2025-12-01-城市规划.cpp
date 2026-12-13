#include <cstdio>
#include <algorithm>
#include <vector>
using namespace std;
const int N = 2005;
int n, m;
vector<int> e[N];
int d[N], mx[N], q[N];
void bfs(int u) {
	for (int i = 1; i <= n; i++)
		d[i] = n + 1;
	d[u] = 0;
	q[1] = u;
	int ql = 1, qr = 1;
	while (ql <= qr) {
		int x = q[ql++];
		for (auto y : e[x])
			if (d[x] + 1 < d[y]) {
				d[y] = d[x] + 1;
				q[++qr] = y;
			}
	}
	mx[u] = d[q[qr]];
}
int main() {
	scanf("%d%d", &n, &m);
	for (int i = 1; i <= m; i++) {
		int u, v;
		scanf("%d%d", &u, &v);
		e[u].emplace_back(v);
		e[v].emplace_back(u);
	}
	int ans = 1;
	for (int i = 1; i <= n; i++) {
		bfs(i);
		if (mx[i] < mx[ans])
			ans = i;
	}
	printf("%d\n", ans);
	return 0;
}
