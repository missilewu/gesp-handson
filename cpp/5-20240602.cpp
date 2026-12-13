#include<bits/stdc++.h>
using namespace std;
map<int,int> mp;
const int N = 1e5+10;
int calc(int x) {
	int res = 0;
	set<int> s;
	for (int i = 2; i * i <= x; i++) {
		if (x % i == 0) {
			s.insert(i);
			while (x% i == 0) {
				x/= i;
			}
		}
	}
	if (x != 1) {
		s.insert(x);
	}

	return (int)s.size();
}
int a[N];
int main() {
	int n;
	cin>>n;
	long long ans = 0;
	int pre = 0;
	for(int i=1; i<=n; i++) {
		cin>>a[i];
		int x = calc(a[i]);
		if(x==2)cout<<"1\n";
		else cout<<"0\n";
	}
}
