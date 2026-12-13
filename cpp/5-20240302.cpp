#include<bits/stdc++.h>
using namespace std;
int main() {
	int n, B;
	cin >> n >> B;
	assert(1 <= n && n <= 1e6);
	assert(1 <= B && B <= 1e6);
	vector<bool> vis = vector<bool>(n + 5, false);
	vector<int> mx_prime_factor = vector<int>(n + 5, 0);
	vector<int> prime;
	mx_prime_factor[1] = 1;
	for (int i = 2; i <= n; i ++) {
		if (! vis[i]) {
			mx_prime_factor[i] = i;
			prime.push_back(i);
		}
		for (int p : prime) {
			if (1ll * p * i > n)
				break ;
			vis[i * p] = 1;
			mx_prime_factor[i * p] = max(mx_prime_factor[i * p],
			                             max(mx_prime_factor[i], p));
			if (i % p == 0)
				break ;
		}
	}
	int ans = 0;
	for (int i = 1; i <= n; i ++)
		ans += (mx_prime_factor[i] <= B);
	cout << ans;
	return 0;
}
