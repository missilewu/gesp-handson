#include <cstdio>
#include <cmath>
#include <algorithm>
using namespace std;
const int N = 1e6 + 5;
const int mod = 1e9;
const double ln2 = log(2);
const double ln3 = log(3);
int f[N];
double lnf[N];
int main() {
	f[0] = f[1] = 1;
	for (int i = 0; i < N; i++) {
		if (i + 2 < N && lnf[i] + ln2 > lnf[i + 2]) {
			lnf[i + 2] = lnf[i] + ln2;
			f[i + 2] = 2ll * f[i] % mod;
		}
		if (i + 3 < N && lnf[i] + ln3 > lnf[i + 3]) {
			lnf[i + 3] = lnf[i] + ln3;
			f[i + 3] = 3ll * f[i] % mod;
		}
	}
	int t;
	scanf("%d", &t);
	while (t--) {
		int n;
		scanf("%d", &n);
		printf("%d\n", f[n]);
	}
	return 0;
}
