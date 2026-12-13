#include <iostream>
using namespace std;
int main() {
	int l, r, ans = 0;
	cin >> l >> r;
	for(int i = l; i <= r; i++) {
		int t = i;
		while(t && t % 2 == 0)
			t /= 2;
		while(t && t % 5 == 0)
			t /= 5;
		if(t == 1)
			ans++;
	}
	cout << ans;
	return 0;
}
