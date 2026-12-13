#include <iostream>
#include <vector>
#include <numeric>
#include <algorithm>

using namespace std;

// 修改 check 函数
// 增加 vector<vector<int>>& result 参数，用于记录分组详情
// 如果返回 true，result 中会保存具体的分组数据
bool check(int max_sum, const vector<int>& A, int M, vector<vector<int>>& result) {
    int current_sum = 0;
    int count = 1; // 当前分了多少份
    vector<int> current_group; // 当前正在构建的组
    vector<vector<int>> temp_result; // 临时存储所有组

    for (int x : A) {
        if (x > max_sum) return false; // 单个元素超过限制，直接失败

        if (current_sum + x > max_sum) {
            // 加不下了，必须新开一份
            temp_result.push_back(current_group); // 保存旧组
            current_group.clear(); // 清空旧组
            current_group.push_back(x); // 新组加入当前元素
            current_sum = x;
            count++;
        } else {
            // 能加下
            current_group.push_back(x);
            current_sum += x;
        }
    }
    
    // 别忘了把最后一组也加进去
    temp_result.push_back(current_group);

    // 如果分的份数 <= M，说明可行
    if (count <= M) {
        result = temp_result; // 将结果传出
        return true;
    }
    
    return false;
}

int main() {
    vector<int> A = {4, 2, 4, 5, 1};
    int M = 3;
    
    // 确定二分边界
    int left = *max_element(A.begin(), A.end());
    int right = accumulate(A.begin(), A.end(), 0);
    int ans = right;
    
    // 用于存储最终分组结果的变量
    vector<vector<int>> final_groups;

    // 二分过程
    while (left <= right) {
        int mid = left + (right - left) / 2;
        vector<vector<int>> temp_groups; // 临时变量，用于接收 check 的结果
        
        if (check(mid, A, M, temp_groups)) {
            ans = mid;
            final_groups = temp_groups; // 记录当前最优解的分组
            right = mid - 1; // 尝试找更小的最大值
        } else {
            left = mid + 1;
        }
    }
    
    cout << "最小化的最大和为: " << ans << endl;
    cout << "具体分组如下:" << endl;
    
    for (int i = 0; i < final_groups.size(); i++) {
        cout << "第 " << i + 1 << " 份: {";
        for (int j = 0; j < final_groups[i].size(); j++) {
            cout << final_groups[i][j];
            if (j < final_groups[i].size() - 1) cout << ", ";
        }
        cout << "}" << endl;
    }
    
    return 0;
}
