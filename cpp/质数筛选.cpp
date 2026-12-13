#include <iostream>
#include <vector>
#include <chrono>

using namespace std;

// 埃氏筛：返回筛选出来的素数数组
vector<int> sieveOfEratosthenes(int n) {
	int size=n/2+1;
	vector<bool> isPrime(n+1,true);
	isPrime[0]=false;
	vector<int> prime;
	for(int i=3;i<=n;i+=2){
		int k=(i-1)/2;
		if(isPrime[k]==true){
			prime.push_back(i);
		}
		for(int j=0;j<prime.size();j++){
			
			long long cpst=i*prime[j];
			if(cpst>n){
				break; 
			}	
			int index=(cpst-1)/2;
			isPrime[index]=false;				
			
			if(i%prime[j]==0){
				break;
			}
		}
	}
	
	if(n>=2){
		prime.insert(prime.begin(),2);
	}
	
	return prime;
}

int main() {
	auto start_time=std::chrono::steady_clock::now();
	int limit = 1000*10000;
	auto primes = sieveOfEratosthenes(limit);
	
    auto end_time=std::chrono::steady_clock::now();
    std::chrono::duration<float>elapsed_seconds=end_time-start_time;
    std::cout<<elapsed_seconds.count()<<std::endl;
    
	cout << "小于等于 " << limit << " 的素数有: " << primes.size();
//    for (int p : primes) {
//        cout << p << " ";
//    }
    cout << endl;

    return 0;
}

