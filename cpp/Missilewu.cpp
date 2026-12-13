#include <iostream>

using namespace std;

const int N = 1005, M = 2005;

int h[N], nx[M], to[M], et;
int q[N], ql, qr;
int vis[N];
int ans[N], cnt;
int id[N], od[N];
int n, m;

bool hasPath(int ban) {
	
	ql=qr=0;
	
	for(int i=1; i<=n; ++i) {
		vis[i] = false;
		if(!id[i]) {
			vis[i] = true;
			q[++qr] = i;
		}		
	}
	
	while(ql < qr) {
		int f = q[++ql];
		if(vis[f]) continue;	
		
		for(int j=h[f]; j; j=nx[j]) {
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
	
	cin >> n >> m;
	
	for(int i=0; i<m; ++i) {
		int u, v;
		cin >> u >> v;
		
		to[++et] = v;
		nx[et] = h[u];
		h[u] = et;
		
		id[v]++;
		od[u]++;
	}
	
	for(int i=1; i<=m; ++i) {
		if(!hasPath(i)) {
			cnt++;
			ans[cnt] = i;
		}
	}
	
	cout << cnt << "\n";
	for(int i=1; i<=cnt; ++i) {
		cout << ans[i] << " \n"[i==cnt];
	}
	
	return 0;
}
