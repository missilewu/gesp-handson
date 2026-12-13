#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int binarySearch(vector<int>& a ,int target) {
	int left=0;
	int right=a.size() -1;
	int ans=a.size() ;
	while(left<=right) {
		long long mid=(left+right)/2;
		if(a[mid]>target){
			ans=mid;
			right=mid-1;
		}else if(a[mid]<target){
			left=mid+1;
		}
	}
	return ans; 
}



int main() {
    int n = 5;
    vector<int> arr = {1,2,3,4,6,6,6,6,7,8,9}; 
    int target = 6;
    
	sort(arr.begin(), arr.end()); 
    
    int result = binarySearch(arr, target);
    
    cout << "找到了，下标为: " << result << endl;
 
    return 0;
}
