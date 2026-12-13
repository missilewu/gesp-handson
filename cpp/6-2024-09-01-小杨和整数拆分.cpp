#include<bits/stdc++.h>
using namespace std;
const int N = 1e5+10;
int n;
int dp[N];
int main() {
	cin>>n;
	for(int i=1; i<=n; i++) {
		dp[i]=i;
		for(int j=1; j<=sqrt(i); j++) {
			dp[i] =min(dp[i-j*j]+1,dp[i]);
		}
	}
	cout<<dp[n]<<"\n";
}
