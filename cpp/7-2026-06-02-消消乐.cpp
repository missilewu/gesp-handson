#include <iostream>
#include <algorithm>
using namespace std;
int n;
int a[110];
long long f[110][110];
int main() {
	cin >> n;
	for (int i = 1; i <= n; i++)
		cin >> a[i];
	for (int i = 1; i <= n; i++)
		for (int l = 1, r = i; r <= n; l++, r++)
			for (int k = l; k <= r; k++)
				f[l][r] = max(f[l][r], f[l][k - 1] + f[k + 1][r] + a[l - 1] + a[r + 1]);
	cout << f[1][n] << endl;
	return 0;
}
