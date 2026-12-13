#include <iostream>
#include <vector>
#include <cmath> 
using namespace std;
// 埃氏筛：返回筛选出来的素数数组
vector<int> sieveOfEratosthenes(int n) {
    vector<bool> is_prime(n + 1, true); // 1. 初始化：默认全是质数
	is_prime[0] = is_prime[1] = false; // 0和1不是质数

	// 2. 核心筛除循环
    for (int p = 2; p * p <= n; ++p) {
        if (is_prime[p]) { // 如果p是质数，筛掉它的所有倍数
            // 从 p*p 开始标记，因为更小的倍数已被之前的素数标记过
            // 注意这里的步长是 p: i += p
            for (long long i = (long long)p * p; i <= n; i += p) {
                is_prime[i] = false;
            }
        }
    }

    vector<int> primes;
    // 收集所有素数
    for (int i = 2; i <= n; ++i) {
        if (is_prime[i]) {
            primes.push_back(i);
        }
    }
    return primes;
}

vector<int> sieveOddOnly(int n) {
    vector<bool> is_prime(n + 1, true);
    is_prime[0] = is_prime[1] = false;
    if (n >= 2) is_prime[2] = true; // 2是唯一偶质数
    // 所有偶数（除了2）直接设为非质数
    for (int i = 4; i <= n; i += 2) {
        is_prime[i] = false;
    }
    // 只遍历奇数 p=3,5,7...
    for (int p = 3; p * p <= n; p += 2) {
        if (is_prime[p]) {
            // i 从 p*p 开始，步长 2p（只标记奇数倍）
            // 注意步长的代码变化：i += 2 * p
            for (long long i = (long long)p * p; i <= n; i += 2 * p) {
                is_prime[i] = false;
            }
        }
    }
    
    vector<int> primes;
    // 收集所有素数
    primes.push_back(2);
	// 然后循环 i 从 3 开始，i += 2, 只遍历奇数位，这样能减少一半的判断次数。
    for (int i = 3; i <= n; i+=2) {
        if (is_prime[i]) {
            primes.push_back(i);
        }
    }
    return primes;
}

vector<int> sieveOddOnlyWithCompress(int n) {
	if (n < 2) return {};

    // 1. 确定压缩数组的大小
    // 我们只存奇数。如果 n=10，奇数有 1,3,5,7,9 (共5个)
    // 公式：(n + 1) / 2 或者 n / 2 + (n%2)
    int size = n / 2 + 1; 
    vector<bool> is_prime(size, true);

    // 2. 处理特殊情况：数字 1
    // k=0 对应数字 1。1 不是素数，标记为 false。
    if (size > 0) is_prime[0] = false;

    // 3. 埃氏筛核心逻辑
    // 遍历下标 k，对应真实数字 p = 2*k + 1
    // 优化：只需遍历到 sqrt(n)。
    // 当 p*p > n 时停止，即 (2k+1)^2 > n
    for (int k = 1; k < size; ++k) {
        int p = 2 * k + 1; // 将下标还原为真实数字
        
        // 如果当前数字已经大于 sqrt(n)，后续不需要再筛了
        if ((long long)p * p > n) break;

        if (is_prime[k]) {
            // 4. 标记倍数
            // 从 p*p 开始标记。
            // 步长为 2*p，因为我们要跳过偶数倍数，只标记奇数倍数。
            // 注意：p*p 可能会溢出 int，所以转为 long long
            for (long long i = (long long)p * p; i <= n; i += 2 * p) {
                // 将真实数字 i 转换为压缩下标 idx
                // 公式：idx = (i - 1) / 2
                int idx = (i - 1) / 2;
                is_prime[idx] = false;
            }
        }
    }

    // 5. 收集结果
    vector<int> primes;
    if (n >= 2) primes.push_back(2); // 单独加入偶素数 2

    // 遍历压缩数组，收集剩下的奇素数
    for (int k = 1; k < size; ++k) {
        if (is_prime[k]) {
            int num = 2 * k + 1; // 还原真实数字
            if (num <= n) {
                primes.push_back(num);
            }
        }
    }
    return primes;
}

vector<int> eulerSieve(int n) {
	if (n < 2) return {};
    vector<bool> is_prime(n + 1, true);
    vector<int> primes;
	is_prime[0] = is_prime[1] = false;

    for (int i = 2; i <= n; ++i) {
	    // 如果i是素数，加入列表
        if (is_prime[i]) {
            primes.push_back(i); // i 是素数
        }
        // 用当前已找到的素数去标记合数
        // 注意：这里的 primes[j] 就是前文中的 p
        for (size_t j = 0; j < primes.size() && i * primes[j] <= n; ++j) {
            // 加上 long long 防止乘法溢出
            // 提前判断乘积是否越界
            long long next_composite = (long long)i * primes[j];
            if (next_composite > n) break;
	        // 用 i * p 来标记合数
            is_prime[next_composite] = false;    
            // 关键一步：如果 primes[j] 是 i 的因子，则 i * primes[j] 已经被筛过
            // 或者更准确地说，i 的更大倍数将由 primes[j] 作为最小质因子来筛
            // 这个break是保证 O(n) 线性时间的关键
            if (i % primes[j] == 0) {
                break;
            }
        }
    }
    return primes;
}


std::vector<int> eulerSieveOddOnlyCompressed(int n) {
    if (n < 2) return {};

    // 1. 初始化压缩数组
    // 大小约为 n/2。下标 k 对应真实数字 val = 2*k + 1
    // 例如：k=0 -> 1, k=1 -> 3, k=2 -> 5
    int size = n / 2 + 1;
    std::vector<char> is_prime(size, 1); // 用 char 代替 bool 提速
    std::vector<int> primes;

    // 2. 处理数字 1 (下标 0)
    is_prime[0] = 0; 

    // 3. 主循环：遍历真实数字 i
    // 我们从 i=3 开始，每次 i+=2 (只遍历奇数)
    // 注意：数字 2 需要特殊处理，稍后加入
    for (int i = 3; i <= n; i += 2) {
        int k = (i - 1) / 2; // 当前数字 i 对应的压缩下标

        // --- 步骤 A: 判断 i 是否为素数 ---
        if (is_prime[k]) {
            primes.push_back(i);
        }

        // --- 步骤 B: 用已有的素数 p 去筛掉合数 i * p ---
        for (int p : primes) {
            // 1. 边界检查：如果 i * p 超出范围，停止
            // 注意使用 long long 防止乘法溢出
            long long composite = (long long)i * p;
            if (composite > n) break;

            // 2. 核心逻辑：欧拉筛的精髓
            // 如果 p 是 i 的因子 (i % p == 0)，说明 p 是 composite 的最小质因子
            // 此时必须 break，保证每个合数只被筛一次
            if (i % p == 0) {
                // 标记 i * p 为合数
                if (composite % 2 == 1) { // 只有奇数合数才在数组里
                    int idx = (composite - 1) / 2;
                    is_prime[idx] = 0;
                }
                break; // 关键跳出
            }
            
            // 如果 p 不是 i 的因子，说明 p 是 composite 的最小质因子
            // 标记 i * p 为合数
            if (composite % 2 == 1) { // 同样只标记奇数
                int idx = (composite - 1) / 2;
                is_prime[idx] = 0;
            }
        }
    }

    // 4. 收集结果
    // 别忘了把唯一的偶素数 2 加上
    if (n >= 2) {
        primes.insert(primes.begin(), 2);
    }
    
    return primes;
}

int main() {
    int limit = 30;
    cout << "请输入上限（正整数）: ";
    cin >> limit;
    
    cout << "小于等于 " << limit << " 的素数有: " << endl;
    vector<int> primes; 
	    
    cout <<  "===埃氏===" << endl; 
    primes = sieveOfEratosthenes(limit);
    for (int p : primes) {
        cout << p << " ";
    }
    cout << endl << endl;
    
    cout <<  "===埃氏跳偶===" << endl; 
    primes = sieveOddOnly(limit);
    for (int p : primes) {
        cout << p << " ";
    }
    cout << endl << endl;
    
	cout <<  "===埃氏跳偶带压缩===" << endl; 
    primes = sieveOddOnlyWithCompress(limit);
    for (int p : primes) {
        cout << p << " ";
    }
    cout << endl << endl;

	cout <<  "===欧拉===" << endl; 
    primes = eulerSieve(limit);
    for (int p : primes) {
        cout << p << " ";
    }   
    cout << endl << endl;
    
    cout <<  "===欧拉跳偶带压缩===" << endl; 
    primes = eulerSieveOddOnlyCompressed(limit);
    for (int p : primes) {
        cout << p << " ";
    }   
    cout << endl << endl;   
    
    
    return 0;
}
