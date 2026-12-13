#include <iostream>
using namespace std;

// --- 0. 定义常量与结构体 ---
const int MAX_SIZE = 100; // 定义链表最大容量
const int NIL = -1;       // 用 -1 表示空指针 (nullptr)

struct Node {
    int data;
    int next; // 【关键修改】这里不再是 Node* 指针，而是数组下标 (int)
    
    Node() : data(0), next(NIL) {} // -1 代表 nullptr
};

// 全局内存池（模拟堆内存）
// pool[0] 固定作为头结点
Node pool[MAX_SIZE]; 

// 全局变量：空闲链表的头下标
// 初始时，所有节点连成一条空闲链：1->2->3...->MAX_SIZE-1
int freeHead = 1; 

// 初始化内存池（将空闲节点串联起来）
void initPool() {
    for (int i = 1; i < MAX_SIZE - 1; i++) {
        pool[i].next = i + 1;
    }
    pool[MAX_SIZE - 1].next = NIL; // 最后一个节点指向空
    freeHead = 1; // 重置空闲链表头
}

// 模拟 malloc/new：从空闲链表获取一个节点
int allocateNode() {
    if (freeHead == NIL) {
        cout << "Error: Memory Pool Overflow!" << endl;
        return NIL; // 内存已满
    }
    int newNodeIndex = freeHead;      // 取出当前空闲节点
    freeHead = pool[freeHead].next;   // 移动空闲链表头
    return newNodeIndex;
}

// 模拟 free/delete：将节点归还给空闲链表
void freeNode(int index) {
    if (index < 0 || index >= MAX_SIZE) return;
    pool[index].next = freeHead; // 将节点插回空闲链表头部
    freeHead = index;
}

// --- 1. 初始化链表 ---
// 返回头结点的下标（固定为0）
int initList() {
    initPool(); // 初始化内存池
    pool[0].data = 0; // 头结点数据
    pool[0].next = NIL; // 头结点指向空
    return 0; // 返回头结点下标
}

// --- 2. 遍历 (Traversal) ---
void traverse(int head) {
    int curr = pool[head].next; // 从第一个有效节点开始
    
    if (curr == NIL) {
        cout << "List is empty." << endl;
        return;
    }

    cout << "List: ";
    while (curr != NIL) {
        cout << pool[curr].data << " -> ";
        curr = pool[curr].next;
    }
    cout << "NULL" << endl;
}

// --- 3. 搜索 (Search) ---
// 返回找到的节点下标，若未找到返回 NIL
int search(int head, int target) {
    int curr = pool[head].next;
    while (curr != NIL) {
        if (pool[curr].data == target) {
            return curr;
        }
        curr = pool[curr].next;
    }
    return NIL;
}

// --- 4. 头部插入 (Insert at Head) ---
void insertAtHead(int head, int val) {
    int newIndex = allocateNode(); // 申请新节点
    if (newIndex == NIL) return;

    pool[newIndex].data = val;
    
    // 1. 新节点指向原来的第一个有效节点
    pool[newIndex].next = pool[head].next;
    // 2. 头结点指向新节点
    pool[head].next = newIndex;
}

// --- 5. 尾部插入 (Insert at Tail) ---
void insertAtTail(int head, int val) {
    int newIndex = allocateNode();
    if (newIndex == NIL) return;

    pool[newIndex].data = val;
    pool[newIndex].next = NIL;

    int curr = head;
    // 找到最后一个节点
    while (pool[curr].next != NIL) {
        curr = pool[curr].next;
    }
    pool[curr].next = newIndex;
}

// --- 6. 指定位置插入 (Insert after a specific node) ---
void insertAfter(int prevIndex, int val) {
    if (prevIndex == NIL) {
        cout << "Error: Previous node cannot be nullptr." << endl;
        return;
    }

    int newIndex = allocateNode();
    if (newIndex == NIL) return;

    pool[newIndex].data = val;
    pool[newIndex].next = pool[prevIndex].next;
    pool[prevIndex].next = newIndex;
}

// --- 7. 删除节点 (Delete by value) ---
bool deleteNode(int head, int target) {
    if (pool[head].next == NIL) return false;

    int curr = head; // 从头结点开始找前驱
    
    // 寻找前驱节点
    while (pool[curr].next != NIL && pool[pool[curr].next].data != target) {
        curr = pool[curr].next;
    }

    // 如果找到了目标节点
    if (pool[curr].next != NIL) {
        int temp = pool[curr].next;       // 记录要删除的节点下标
        pool[curr].next = pool[temp].next; // 跳过目标节点
        freeNode(temp);                // 【关键】归还内存
        return true;
    }

    return false;
}

// --- 8. 反转链表 (Reverse) ---
void reverseList(int head) {
    int prev = NIL;
    int curr = pool[head].next;
    int nextTemp = NIL;

    while (curr != NIL) {
        nextTemp = pool[curr].next; // 暂存下一个
        pool[curr].next = prev;     // 反转指向
        prev = curr;                // 指针后移
        curr = nextTemp;
    }
    // 更新头结点的 next 指向新的首节点
    pool[head].next = prev;
}

// --- 9. 清理链表 (Clear) ---
// 将所有节点归还给空闲链表
void clearList(int head) {
    int curr = pool[head].next;
    while (curr != NIL) {
        int temp = curr;
        curr = pool[curr].next;
        freeNode(temp); // 归还节点
    }
    pool[head].next = NIL; // 重置头结点
}

// ================= 主函数测试 =================
int main() {
    // 初始化，返回头结点下标 0
    int myList = initList(); 

    cout << "--- 1. 头部插入测试 (5, 4, 3) ---" << endl;
    insertAtHead(myList, 3);
    insertAtHead(myList, 4);
    insertAtHead(myList, 5);
    traverse(myList); 

    cout << "\n--- 2. 尾部插入测试 (追加 6, 7) ---" << endl;
    insertAtTail(myList, 6);
    insertAtTail(myList, 7);
    traverse(myList); 

    cout << "\n--- 3. 搜索测试 (查找 4) ---" << endl;
    int foundIndex = search(myList, 4);
    if (foundIndex != NIL) cout << "Found 4 at index: " << foundIndex << ", Value: " << pool[foundIndex].data << endl;
    else cout << "4 not found." << endl;

    cout << "\n--- 4. 插入测试 (在 4 后面插入 100) ---" << endl;
    if (foundIndex != NIL) {
        insertAfter(foundIndex, 100);
        traverse(myList); 
    }

    cout << "\n--- 5. 删除测试 (删除头节点 5) ---" << endl;
    if (deleteNode(myList, 5)) {
        cout << "Deleted 5 successfully." << endl;
        traverse(myList); 
    } 

    cout << "\n--- 6. 反转测试 ---" << endl;
    cout << "Before Reverse: ";
    traverse(myList);
    reverseList(myList);
    cout << "After Reverse:  ";
    traverse(myList); 

    cout << "\n--- 7. 清理内存 ---" << endl;
    clearList(myList);
    traverse(myList); 

    return 0;
}
