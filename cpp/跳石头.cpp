#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

// 全局变量，方便 check 函数访问
int L, N, M;
vector<int> rocks;

// 1. 编写 check 函数
// 判断：如果要求每一步跳跃距离至少为 dist，需要移走的石头数量是否 <= M？
bool check(int dist) {
    int count = 0;      // 记录移走的石头数量
    int last_pos = 0;   // 上一块保留的石头位置（初始为起点 0）
    
    // 遍历每一块石头
    for (int i = 0; i < N; ++i) {
        // 如果当前石头距离上一块保留的石头太近（小于 dist）
        if (rocks[i] - last_pos < dist) {
            count++; // 必须移走当前这块石头
        } else {
            last_pos = rocks[i]; // 否则，保留这块石头，更新上一块的位置
        }
    }
    
    // 检查最后一步：从最后一块保留的石头跳到终点 L
    // 如果距离不够，说明这个 dist 是不可行的，必须返回 false
    if (L - last_pos < dist) {
        return false; 
    }
    
    // 注意：最后一步是跳到终点 L
    // 如果最后一块保留的石头距离终点太近，其实不需要移走终点，
    // 因为题目只允许移走中间的 N 块石头。
    // 但逻辑上，我们只要看移走的中间石头数量是否满足要求即可。
    
    return count <= M;
}

int main() {
    // 输入：L(总长), N(石头数), M(最多移走数)
    if (!(cin >> L >> N >> M)) return 0;
    
    rocks.resize(N);
    for (int i = 0; i < N; ++i) {
        cin >> rocks[i];
    }
    
    // 2. 确定二分边界
    int left = 1;           // 最小距离至少是 1
    int right = L;          // 最大距离不可能超过总长 L
    int ans = 0;
    
    // 3. 二分过程
    while (left <= right) {
        int mid = left + (right - left) / 2;
        
        if (check(mid)) {
            ans = mid;       // mid 可行，记录答案
            left = mid + 1;  // 尝试找更大的最小距离（向右逼近）
        } else {
            right = mid - 1; // mid 不可行（距离太大了），尝试更小的距离（向左逼近）
        }
    }
    
    cout << ans << endl;
    
    return 0;
}
