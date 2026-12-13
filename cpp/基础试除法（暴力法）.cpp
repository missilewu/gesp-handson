#include <iostream>
#include<chrono>

using namespace std;
bool isPrime3(int n){
	if(n<2) return false;
	if(n<4) return true;
	if(n%2==0||n%3==0) return false;
	
	for(int i=5;i*i<=n;i+=6){
		if(n%i==0||n%(i+2)==0) return false;
	}
	return true;
}


bool isPrime2(int n) {
    if (n <= 1) return false; // 1 及以下的数不是素数
    if (n == 2) return true; // 2 是唯一的偶素数    
    if (n % 2 == 0) return false; // 剩下的偶数（4,6,8...）一定不是素数
  
    // 核心优化：只检查 奇数 (3,5,7,9...)，步长为 2
    // 循环到 sqrt(n) 为止
    for (int i = 3; i * i <= n; i += 2) {
        if (n % i == 0)
            return false;
    }
    
    return true;
}

// 判断 n 是否为素数
bool isPrime(int n) {
    if (n <= 1) return false; // 1及以下的数不是素数
    for (int i = 2; i*i <= n; ++i) { // 只需检查到 sqrt(n)
        if (n % i == 0) return false; // 如果能被 i 整除，则不是素数
    }
    return true;
}

int main() {
    auto start_time=std::chrono::steady_clock::now();
	int count = 0;
    for(auto j=2;j<1000*10000;j++){
	    if (isPrime3(j)) {
	    	count++;
		}
	}   
    
	// end time
    auto end_time=std::chrono::steady_clock::now();

    // end time - start time
    std::chrono::duration<float>elapsed_seconds=end_time-start_time;

    // print elapsed seconds
    std::cout<<elapsed_seconds.count()<<std::endl;
    
	cout << count << endl;

    return 0;
}
