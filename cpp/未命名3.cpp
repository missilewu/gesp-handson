#include <iostream>
#include <vector>
using namespace std;
vector<long long> factorization(long long n){
	vector<long long> ans;
	for(long long i=2;i*i<=n;i++){
		while(n%i==0){
			ans.push_back(i);
			n/=i;
		}
	}
	if(n>1){
		ans.push_back(n);
	}
	return ans;
}
int main(){
	long long n;
	cin>>n;
	auto a=factorization(n);
	for(long long x : a){
		cout<<x<<" "; 
	}
	cout<<endl;
}
