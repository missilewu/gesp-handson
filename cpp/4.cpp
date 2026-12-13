#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int binarySearch(vector<int>& a ,int target) {
	int left=0;
	int right=a.size() -1;
	while(left<=right) {
		long long mid=(left+right)/2;
		if(a[mid]>=target){
			return mid;
			
		}else if(a[mid]>target){
			left=mid+1;
		}else if(a[mid]<target){
			
		}
	}
	return -1;
}

int main() {
    int n = 5;
    vector<int> arr = {1,2,3,4,6,6,6,6,7,8,9}; 
    int target = 6;
    
	 sort(arr.begin(), arr.end()); 
    
    int result = binarySearch(arr, target);
    
    if (result != -1) {
        cout << "找到了，下标为: " << result << endl;
    } else {
        cout << "没找到" << endl;
    }
    return 0;
}
