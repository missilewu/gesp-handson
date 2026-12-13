#include <cstdio>
#include <algorithm>
using namespace std;
const int N = 105;
const int C = 505;
const int D = N * C * 2;
int n;
int f[D];
int main() {
	scanf("%d", &n);
	for (int i = 0; i < D; i++)
		f[i] = -1e9;
	f[N * C] = 0;
	while (n--) {
		int a, b;
		scanf("%d%d", &a, &b);
		int x = a + b, y = a - b;
		if (y <= 0) {
			for (int i = -y; i < D; i++)
				f[i + y] = max(f[i + y], f[i] + x);
		} else {
			for (int i = D - y - 1; i; i--)
				f[i + y] = max(f[i + y], f[i] + x);
		}
	}
	printf("%d\n", f[N * C]);
	return 0;
}
