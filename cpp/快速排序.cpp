#include <iostream>
#include <vector>
using namespace std;

// 打印数组
void printArr(vector<int>& arr, int left, int right) {
    for (int i = left; i <= right; i++) {
        cout << arr[i] << " ";
    }
}

// 分区函数
int partition(vector<int>& arr, int left, int right) {
    int pivot = arr[left];
    int i = left + 1;
    int j = right;

    cout << "→ 分区数组：[";
    printArr(arr, left, right);
    cout << "], 基准值：" << pivot << "\n";

    while (i <= j) {
        while (i <= j && arr[i] <= pivot) i++;
        while (i <= j && arr[j] > pivot) j--;
        if (i < j) {
            swap(arr[i], arr[j]);
            cout << "  交换元素：" << arr[j] << " 和 " << arr[i] << "，数组变为：[";
            printArr(arr, left, right);
            cout << "]\n";
        }
    }
    swap(arr[left], arr[j]);
    cout << "  基准值归位：" << pivot << " 移至位置 " << j << "，分区后数组：[";
    printArr(arr, left, right);
    cout << "]\n\n";

    return j;
}

// 快速排序主函数
void quickSort(vector<int>& arr, int left, int right) {
    if (left < right) {
        cout << "处理子数组：[";
        printArr(arr, left, right);
        cout << "]\n";

        int pivotIndex = partition(arr, left, right);
        quickSort(arr, left, pivotIndex - 1);  // 递归左子数组
        quickSort(arr, pivotIndex + 1, right); // 递归右子数组
    } else if (left == right) {
        cout << "最小单元：[" << arr[left] << "]，无需分区\n\n";
    }
}

int main() {
    vector<int> arr = {38, 27, 43, 3, 9, 82, 10};
    cout << "原始数组：";
    for (int x : arr) cout << x << " ";
    cout << "\n-------------------------\n";

    quickSort(arr, 0, arr.size() - 1);

    cout << "-------------------------\n最终排序：";
    for (int x : arr) cout << x << " ";
    return 0;
}

