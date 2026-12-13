#include <cstdio>
#include <algorithm>
using namespace std;
const int N = 305;
int n;
int c[N], a[N];
int f[N][N];
int ans;
int main() {
	scanf("%d", &n);
	for (int i = 1; i <= n; i++)
		scanf("%d", &c[i]);
	for (int i = 1; i <= n; i++)
		scanf("%d", &a[i]);
	sort(c + 1, c + n + 1);
	for (int i = n; i >= 1; i--)
		for (int j = 1; j <= n; j++)
			for (int k = i; k <= n; k++) {
				int diff = 0;
				if (i > 1)
					diff = c[n - j + 1] - c[j];
				f[j][k] = max(f[j][k], f[j - 1][k - i] + a[i] + diff);
				if (k == n)
					ans = max(ans, f[j][k]);
			}
	printf("%d\n", ans);
	return 0;
}
