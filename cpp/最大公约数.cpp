#include <iostream>
using namespace std;

long long gcf(long long a,long long b){
	while(b!=0){
		long long temp=b;
		b=a%b;
		a=temp;
	}
	return a;
}

long long lcm(long long a,long long b){
	return a/gcf(a,b)*b;
}

int main(){
	long long a,b;
	cin>>a>>b;
	long long n=gcf(a,b);
	long long m=lcm(a,b);
	cout<<n<<" "<<m<<endl; 
}
