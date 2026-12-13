#include <iostream>
using namespace std;

int p[1005];
int dp[1005];

int main() {
    int n = 0;
    cin >> n;
    for(int i = 1; i <= n; i++) {
        cin >>p[i];
    }

    for(int i = 1; i <= n; i++) {
        for(int j = i; j <= n; j++) {
            dp[j] = max(dp[j], dp[j-i] + p[i]); 
        }
    }

    int res = dp[n];
    cout << res << endl;
}