#include <cstdio>
#include <cmath>
#include <algorithm>
using namespace std;

const int N = 1e6 + 5;    // 数据范围上限，开5个冗余避免越界
const int mod = 1e9;      // 题目要求的模数 10^9
const double ln2 = log(2); // 预计算ln2，避免循环中重复计算
const double ln3 = log(3); // 预计算ln3

int f[N];       // f[i]：i拆分后最大乘积模mod的结果
double lnf[N];  // lnf[i]：对应乘积的自然对数值，用于比较大小

int main() {
	f[0] = f[1] = 1;
	for (int i = 2; i < N; i++) {
		// 从i-2转移（加一个2）
		if (lnf[i-2] + ln2 > lnf[i]) {
			lnf[i] = lnf[i-2] + ln2;
			f[i] = 2ll * f[i-2] % mod;
		}
		// 从i-3转移（加一个3）
		if (i >= 3 && lnf[i-3] + ln3 > lnf[i]) {
			lnf[i] = lnf[i-3] + ln3;
			f[i] = 3ll * f[i-3] % mod;
		}
	}

	int t;
	scanf("%d", &t);
	while (t--) {
		int n;
		scanf("%d", &n);
		printf("%d\n", f[n]); // 预处理完成，每组查询O(1)输出
	}
	return 0;
}
