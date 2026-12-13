#include <cstdio>
using namespace std;
const int N = 1e5 + 5;
int n, m, deg[N];
long long ans;
int main() {
	scanf("%d%d", &n, &m);
	while (m--) {
		int u, v;
		scanf("%d%d", &u, &v);
		deg[u]++;
		deg[v]++;
	}
	for (int i = 1; i <= n; i++)
		ans += 1ll * deg[i] * (deg[i] - 1) / 2;
	printf("%lld\n", ans);
	return 0;
}
