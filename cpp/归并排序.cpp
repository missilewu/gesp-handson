#include <iostream>
#include <vector>
using namespace std;

// 合并两个有序子数组：[left, mid] 和 [mid+1, right]
void merge(vector<int>& arr, int left, int mid, int right) {
    int n1 = mid - left + 1; // 左子数组长度
    int n2 = right - mid;    // 右子数组长度
    vector<int> L(n1), R(n2); // 临时数组存储子数组元素

    // 复制原数组元素到临时数组
    for (int i = 0; i < n1; i++) L[i] = arr[left + i];
    for (int j = 0; j < n2; j++) R[j] = arr[mid + 1 + j];

    // 双指针合并临时数组到原数组
    int i = 0, j = 0, k = left;
    while (i < n1 && j < n2) {
        if (L[i] <= R[j]) {
            arr[k++] = L[i++];
        } else {
            arr[k++] = R[j++];
        }
    }
    // 复制剩余元素
    while (i < n1) arr[k++] = L[i++];
    while (j < n2) arr[k++] = R[j++];
}

// 归并排序主函数
// 要结合上面的逐层展示的步骤来看：左半部分、右半部分和整体合并三大步
void mergeSort(vector<int>& arr, int left, int right) {
    if (left < right) {
        int mid = left + (right - left) / 2; // 防止整数溢出
        mergeSort(arr, left, mid);   // 递归排序左子数组
        mergeSort(arr, mid + 1, right); // 递归排序右子数组
        merge(arr, left, mid, right); // 合并两个有序子数组
    }
}

int main() {
    vector<int> arr = {38, 27, 43, 3, 9, 82, 10};
    mergeSort(arr, 0, arr.size() - 1);
    for (int x : arr) cout << x << " ";
    return 0;
}
