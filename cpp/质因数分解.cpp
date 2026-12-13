#include <iostream>
#include <vector>
#include <cmath>

using namespace std;

int main() {
    // 1. 定义变量
    int n;
    // 读取用户输入的合数（或质数）
    if (!(cin >> n)) return 0; 

    // 保存原始数值，用于最后的输出（因为n在过程中会被改变）
    int original_n = n;
    
    // 使用 vector 容器来存储所有的质因数
    vector<int> factors;

    // 2. 第一步：处理质因数 2
    // 只要 n 是偶数，就不断除以 2
    while (n % 2 == 0) {
        factors.push_back(2);
        n = n / 2;
    }

    // 3. 第二步：处理奇数质因数
    // 从 3 开始，每次增加 2 (只检查 3, 5, 7, 9...)
    // 循环条件：i * i <= n 等价于 i <= sqrt(n)
    // 注意：这里使用 i * i <= n 可以避免引入浮点数运算，精度更高
    for (int i = 3; i * i <= n; i += 2) {
        // 如果 n 能被 i 整除
        while (n % i == 0) {
            factors.push_back(i);
            n = n / i;
        }
    }

    // 4. 第三步：处理剩余的情况
    // 如果循环结束后，n 仍然大于 2，说明剩下的这个 n 本身就是一个质数
    // 例如：输入 14，除完 2 后剩 7，循环结束，7 就是最后一个质因数
    if (n > 2) {
        factors.push_back(n);
    }

    // 5. 格式化输出结果
    // 格式通常为：60=2*2*3*5
    cout << original_n << "=";
    for (int i = 0; i < factors.size(); i++) {
        cout << factors[i];
        // 如果不是最后一个数，输出乘号
        if (i < factors.size() - 1) {
            cout << "*";
        }
    }
    cout << endl;

    return 0;
}
