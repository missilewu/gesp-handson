#include <iostream>

using namespace std;

const int N = 1005, M = 2005;

int h[N], to[M], nx[M], et;
int id[N], od[N];
bool vis[N];
int q[N], ql, qr;
int ans[M], cnt;

int n, m;

bool hasPath(int ban) {
	ql = qr = 0;
	for(int i=1; i<=n; i++) {
		vis[i] = false;
		if(!id[i]) {
			q[++qr] = i;
			vis[i] = true;
		}
	}

	while(ql < qr) {
		int u = q[++ql];
		for(int j = h[u]; j; j=nx[j]) {
			if(j == ban) continue;
			int v = to[j];
			
			if(vis[v]) continue;
			if(!od[v]) return true;
			
			vis[v] = true;
			q[++qr] = v;
		}
	}	 
	
	return false;
}

int main() {
	
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	
	cin>>n>>m;
	
	for(int i=1; i <=m; i++) {
		int u, v;
		
		cin >> u >> v;
		
		to[++et] = v;
		nx[et] = h[u];
		h[u] = et;
		
		id[v]++;
		od[u]++; 
	}
	
	int cnt = 0;
	for(int i=1; i<=m; i++) {
		if(!hasPath(i)) {
			ans[++cnt] = i;
		}
	}
	
	cout << cnt << "\n";
	for(int i=1; i<=cnt; ++i) {
		cout << ans[i] << " \n"[i==cnt];
	}
	
	return 0;
}
