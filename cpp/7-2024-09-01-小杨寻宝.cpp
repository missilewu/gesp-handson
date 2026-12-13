#include<bits/stdc++.h>
using namespace std;
const int N = 1e5+10;
vector<int> g[N];
int col[N],dep[N],has[N];
void dfs(int x,int fa) {
	dep[x]=dep[fa]+1;
	for(auto i:g[x]) {
		if(i!=fa) {
			dfs(i,x);
		}
	}
}
bool dfs2(int x,int fa) {
	for(auto i:g[x]) {
		if(i!=fa) {
			auto res = dfs2(i,x);
			if(res==false)return false;
			if(has[i]||col[i])has[x]++;
		}
	}
	if(has[x]>1)return false;
	return true;
}

int main() {
	int t;
	cin>>t;
	while(t--) {
		int n;
		cin>>n;
		for(int i=1; i<=n; i++) {
			dep[i]=0;
			g[i].clear();
			cin>>col[i];
		}
		for(int i=1; i<n; i++) {
			int u,v;
			cin>>u>>v;
			g[u].push_back(v);
			g[v].push_back(u);
		}
		dfs(1,0);
		int mx=0,pos=0;
		for(int i=1; i<=n; i++) {
			has[i]=0;
			if(col[i]) {
				if(dep[i]>mx) {
					mx=dep[i];
					pos=i;
				}
			}
		}
		bool res= dfs2(pos,0);
		if(res)cout<<"Yes\n";
		else cout<<"No\n";
	}
}
