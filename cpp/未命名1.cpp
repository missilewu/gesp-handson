#include <iostream>
#include <cmath>
#include <algorithm>
using namespace std;

const int MOD = 1000000000;
const int MAXN = 1000005;
const double ln2 = log(2);
const double ln3 = log(3);

long long dp[MAXN];   // 存模后结果，用于输出
double lndp[MAXN];    // 存对数值，用于比较大小

int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);

	dp[1] = 1;
	lndp[1] = log(1);
	dp[2] = 2;
	lndp[2] = ln2;
	dp[3] = 3;
	lndp[3] = ln3;

	for(int i = 4; i < MAXN; i++) {
		double opt1 = lndp[i-2] + ln2;
		double opt2 = lndp[i-3] + ln3;

		if(opt1 > opt2) { // 用对数判断谁更大
			lndp[i] = opt1;
			dp[i] = dp[i-2] * 2 % MOD;
		} else {
			lndp[i] = opt2;
			dp[i] = dp[i-3] * 3 % MOD;
		}
	}

	int t;
	cin >> t;
	while(t--) {
		int n;
		cin >> n;
		cout << dp[n] << '\n';
	}
	return 0;
}

