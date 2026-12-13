#include<bits/stdc++.h>
using namespace std;
const int N = 505;
int dp[N][1005];
char a[N][N];
int n, m, x;
int main() {
	int t;
	scanf("%d", &t);
	while(t--) {
		scanf("%d%d%d", &n, &m, &x);
		for(int i = 1; i <= m; i++) for(int j = 0; j <= x; j++) dp[i][j] = 0;
		for(int i = 1; i <= n; i++) scanf("%s", a[i] + 1);
		for(int i = 1; i <= n; i++) {
			for(int j = 1; j <= m; j++) {
				for(int k = x; k>=0; k--) {
					if(a[i][j] == '1')
						dp[j][k] = max(dp[j][k], dp[j - 1][k]) + 1;
					if(a[i][j] == '0')
						dp[j][k] = max(dp[j][k], dp[j - 1][k]);
					if(a[i][j] == '?') {
						if(!k) dp[j][k] = max(dp[j][k], dp[j - 1][k]);
						else dp[j][k] = max(max(dp[j][k], dp[j - 1][k]), max(dp[j][k
							                    - 1], dp[j - 1][k - 1]) + 1);
					}
				}
			}
		}
		int ans = 0;
		for(int k = 0; k <= x; k++) ans = max(ans, dp[m][k]);
		printf("%d\n", ans);
	}
}
