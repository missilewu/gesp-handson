#include <bits/stdc++.h>
using namespace std;
const int N = 2e5 + 5;
int n;
long long b[N], c[N], d[N];
long long ans;
int main() {
	scanf("%d", &n);
	assert(1 <= n && n <= 1e5);
	for (int i = 1; i <= 2 * n; i++)
		scanf("%lld", &b[i]), assert(0 <= b[i] && b[i] <= 1e9);
	for (int i = 1; i <= 2 * n; i++)
		scanf("%lld", &c[i]), assert(0 <= c[i] && c[i] <= 1e9);
	for (int i = 1; i <= 2 * n; i++) {
		ans += b[i];
		d[i] = c[i] - b[i];
	}
	sort(d + 1, d + 2 * n + 1);
	for (int i = n + 1; i <= 2 * n; i++)
		ans += d[i];
	printf("%lld\n", ans);
	return 0;
}
