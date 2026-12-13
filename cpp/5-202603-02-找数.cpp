#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;
int main() {
	int n, m, l, r, mid;
	bool ok;
	cin >> n >> m;
	vector<int> a(n);
	for(int i = 0; i < n; i++)
		cin >> a[i];
	sort(a.begin(), a.end());
	int ans = 0;
	for(int i = 0, b; i < m; i++) {
		cin >> b;
		ok = false;
		l = 0;
		r = n-1;
		while(l <= r) {
			mid = l + (r-l)/2;
			if(a[mid] > b) r = mid - 1;
			else if(a[mid] < b) l = mid + 1;
			else {
				ok = true;
				break;
			}
		}
		if(ok) ans++;
	}
	cout << ans;
	return 0;
}
