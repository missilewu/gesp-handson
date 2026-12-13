#include <bits/stdc++.h>
using namespace std;
#define ll long long
ll dp[50010];
ll solve(int n, int P, int Q, vector<pair<int, int>>& weapons) {
	dp[0] = 0;
	for (auto& weapon : weapons) {
		int p = weapon.first;
		int c = weapon.second;
		for (int j = Q; j >= c; --j) {
			if (dp[j - c]>=0) {
				dp[j] = max(dp[j], dp[j - c] + p);
			}
		}
	}
	for (int j = 0; j <= Q; ++j) {
		if (dp[j] >= P) {
			return j;
		}
	}
	return -1;
}
int main() {
	int t;
	cin>>t;
	while(t--) {
		int n, P, Q;
		cin >> n >> P >> Q;
		memset(dp,-0x3f,sizeof dp);
		vector<pair<int, int> > weapons(n);
		for (int i = 0; i < n; ++i) {
			cin >> weapons[i].first >> weapons[i].second;
		}
		cout << solve(n, P, Q, weapons) << "\n";
	}
	return 0;
}
