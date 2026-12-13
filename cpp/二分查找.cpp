#include <iostream>
#include <vector>
#include <algorithm> // 包含 sort 函数
using namespace std;

// 基础二分查找函数
// 在有序数组 a 中查找 target，如果找到返回下标，否则返回 -1
int binarySearch(vector<int>& a, int target) {
	int l = 0;
	int r = a.size();
	while(l < r) {
		int mid = l + (r-l)/2;
		if(a[mid] == target) {
			return mid;
		}
		
		if(a[mid] < target) {
			l = mid + 1;			
		} else {
			r = mid;
		}		
	}

	return -1;
}

// 基础二分查找函数
// 在有序数组 a 中查找 target，如果找到返回下标，否则返回 -1
int binarySearch2(vector<int>& a, int target) {
	int l = 0;
	int r = a.size()-1;
	while(l <= r) {
		int mid = l + (r-l)/2;
		if(a[mid] == target) {
			return mid;
		}
		
		if(a[mid] < target) {
			l = mid + 1;			
		} else {
			r = mid -1;
		}		
	}

	return -1;
}

int main() {
    // 模拟输入
    int n = 5;
    vector<int> arr = {1, 3, 5, 7, 9};
    int target = 5;
    
    // 确保数组有序（如果是题目给定的无序数组，必须加这一行）
    // sort(arr.begin(), arr.end()); 
    
    int result = binarySearch(arr, target);
    
    if (result != -1) {
        cout << "找到了，下标为: " << result << " 数值是：" << arr[result] << endl;
    } else {
        cout << "没找到" << endl;
    }
    return 0;
}
