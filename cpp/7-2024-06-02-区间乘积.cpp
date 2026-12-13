#include<bits/stdc++.h>
using namespace std;
map<int,int> mp;
const int N = 1e5+10;
int calc(int x) {
	int res = 0;
	for (int i = 2; i * i <= x; i++) {
		if (x % i == 0) {
			while (x% i == 0) {
				x/= i;
				res^=(1<<(i-1));
			}
		}
	}
	if (x != 1) {
		res^=(1<<(x-1));
	}
	return res;

}
int a[N];
int main() {
	int n;
	cin>>n;
	long long ans = 0;
	int pre = 0;
	for(int i=1; i<=n; i++) {
		cin>>a[i];
		int res = calc(a[i]);
		pre^=res;
		if(pre==0)
			ans++;
		ans+=mp[pre];
		mp[pre]+=1;
	}
	cout<<ans<<"\n";
}
