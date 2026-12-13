#include <algorithm>
#include <iostream>
#include <queue>
#include <vector>
using namespace std;

struct Highway {
	int u, v;
	int fee, b;
	bool operator<(const Highway &other) const {
		return b == other.b ? fee < other.fee : b < other.b;
	}
};

void solve() {
	int n, m;
	cin >> n >> m;
	vector<Highway> highways(m);
	for (int i = 0; i < m; i ++)
		cin >> highways[i].u >> highways[i].v >> highways[i].fee >> highways[i].b;
	sort(highways.begin(), highways.end());
	vector<vector<const Highway *> > network(n + 1);
	vector<long long> dp1(n + 1, (long long)1e18);
	vector<long long> dpn(n + 1, (long long)1e18);
	dp1[1] = 0, dpn[n] = 0;
	long long answer = (long long)1e18;
	for (int ri = 0; ri < m; ri ++) {
		const Highway &r = highways[ri];
		answer = min(
		             answer,
		             min(dp1[r.u] + dpn[r.v],
		                 dp1[r.v] + dpn[r.u])
		         );
		network[r.u].push_back(&r);
		network[r.v].push_back(&r);
		vector<int> cur;
		cur.push_back(r.u), cur.push_back(r.v);
		for (int t = 0; t < cur.size(); t ++) {
			int i = cur[t];
			for (int t2 = 0; t2 < network[i].size(); t2 ++) {
				const Highway* j = network[i][t2];
				int k = (i == j->u ? j->v : j->u);
				if (dp1[i] + j->fee < dp1[k]) {
					dp1[k] = dp1[i] + j->fee;
					cur.push_back(k);
				}
			}
		}
		cur.clear();
		cur.push_back(r.u), cur.push_back(r.v);
		for (int t = 0; t < cur.size(); t ++) {
			int i = cur[t];
			for (int t2 = 0; t2 < network[i].size(); t2 ++) {
				const Highway* j = network[i][t2];
				int k = (i == j->u ? j->v : j->u);
				if (dpn[i] + j->fee < dpn[k]) {
					dpn[k] = dpn[i] + j->fee;
					cur.push_back(k);
				}
			}
		}
		cur.clear();
	}
	cout << (answer == (long long)1e18 ? -1 : answer) << '\n';
}

int main() {
	solve();
	return 0;
}
