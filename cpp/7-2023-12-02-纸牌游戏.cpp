#include <iostream>
#include <cstring>
#include <vector>
using namespace std;
const int max_n = 1005;
int n;
int a[max_n], b[max_n], c[max_n];
int dp[3][max_n];
int result(int x, int y) {
	if (x == y + 1 || x == y - 2) return 2;
	if (x == y) return 1;
	return 0;
}
int main() {
	ios::sync_with_stdio(false);
	cin >> n;
	for (int i = 1; i <= n; ++i) cin >> a[i];
	for (int i = 1; i < n; ++i) cin >> b[i];
	for (int i = 1; i <= n; ++i) cin >> c[i];
	memset(dp, 128, sizeof(dp));
	for (int k = 0; k < 3; ++k) {
		dp[k][0] = result(k, c[1]) * a[1];
	}
	for (int i = 2; i <= n; ++i)
		for (int j = i - 1; j >= 0; --j)
			for (int k = 0; k < 3; ++k) {
				int curr_score = result(k, c[i]) * a[i];
				dp[k][j] = dp[k][j] + curr_score;
				if (j > 0) {
					for (int l = 0; l < 3; ++l) {
						dp[k][j] = max(dp[k][j], dp[l][j - 1] + curr_score - b[j]);
					}
				}
			}
	int ans = -2e9, x = 0;
	for (int j = 0; j < n; ++j)
		for (int k = 0; k < 3; ++k) {
			ans = max(ans, dp[k][j]);
		}
	cout << ans << '\n';
	return 0;
}
