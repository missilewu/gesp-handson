#include <iostream>

using namespace std;
int main(){
    int a = 10; 
    const int n = 100 + a;   
    char array[n];
	double c=0,f=0,k;
	cin>>k;
	c=k-273.15;
	f=c*1.8+32;
	if(f>212.0){
		cout<<"Temperature is too high!";
	}else{
		printf("%.2f",c);
		cout<<" ";
		printf("%.2f",f);
		cout<<endl;
	}
	return 0;
}