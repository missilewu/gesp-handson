#include <iostream>
#include <cstdio>
#include <cstdlib>
#include <utility>

using namespace std;

// 1. 节点结构体 (保持不变)
struct DNode {
    int data;
    DNode* prev;
    DNode* next;

    DNode(int val) : data(val), prev(nullptr), next(nullptr) {}
};

// 2. 链表描述结构体 (去掉了 tail)
struct DListInfo {
    DNode* head;
    int size;

    DListInfo() : head(nullptr), size(0) {}
};

// --- 核心操作函数集 ---

void init_list(DListInfo& list) {
    list.head = nullptr;
    list.size = 0;
}

DNode* create_node(int value) {
    return new DNode(value);
}

// 头部插入：O(1) - 依然高效
void push_front(DListInfo& list, int value) {
    DNode* newNode = create_node(value);
    
    if (list.head == nullptr) {
        list.head = newNode;
    } else {
        newNode->next = list.head;
        list.head->prev = newNode;
        list.head = newNode;
    }
    list.size++;
}

// 尾部插入：O(N) - 需要遍历找到最后一个节点
void push_back(DListInfo& list, int value) {
    DNode* newNode = create_node(value);
    
    if (list.head == nullptr) {
        list.head = newNode;
    } else {
        // 【关键变化】必须遍历到尾部
        DNode* curr = list.head;
        while (curr->next != nullptr) {
            curr = curr->next;
        }
        
        // 此时 curr 是最后一个节点
        curr->next = newNode;
        newNode->prev = curr;
        // 不需要更新 list.tail，因为没有这个成员
    }
    list.size++;
}

// 在指定节点后插入：O(1) - 只要有了节点指针，操作不变
void insert_after(DListInfo& list, DNode* pos, int value) {
    if (pos == nullptr) return;

    DNode* newNode = create_node(value);
    
    newNode->next = pos->next;
    newNode->prev = pos;
    
    if (pos->next != nullptr) {
        pos->next->prev = newNode;
    } 
    // 注意：如果 pos 是最后一个节点，我们不需要更新任何全局 tail 指针，
    // 因为根本没有 tail 指针需要维护。
    
    pos->next = newNode;
    list.size++;
}

// 查找节点：O(N)
DNode* find_node(const DListInfo& list, int value) {
    DNode* curr = list.head;
    while (curr != nullptr) {
        if (curr->data == value) {
            return curr;
        }
        curr = curr->next;
    }
    return nullptr;
}

// 获取最后一个节点的指针 (辅助函数，因为没存 tail)
// 复杂度 O(N)
DNode* get_tail_node(const DListInfo& list) {
    if (list.head == nullptr) return nullptr;
    DNode* curr = list.head;
    while (curr->next != nullptr) {
        curr = curr->next;
    }
    return curr;
}

// 删除第一个值为 value 的节点
// 如果删除的是尾节点，不需要更新全局 tail，所以逻辑稍微简单一点点
bool remove_node(DListInfo& list, int value) {
    DNode* target = find_node(list, value);
    if (target == nullptr) return false;

    if (target->prev != nullptr) {
        target->prev->next = target->next;
    } else {
        // 删除的是头节点
        list.head = target->next;
    }

    if (target->next != nullptr) {
        target->next->prev = target->prev;
    } 
    // 如果删除的是尾节点 (target->next == nullptr)
    // 在有 tail 的版本中，这里需要执行 list.tail = target->prev;
    // 在本版本中，什么都不用做！这就是少维护一个指针的好处。

    delete target;
    list.size--;
    return true;
}

// 正向遍历：O(N)
void traverse_forward(const DListInfo& list) {
    printf("Forward: ");
    DNode* curr = list.head;
    while (curr != nullptr) {
        printf("%d ", curr->data);
        curr = curr->next;
    }
    printf("\n");
}

// 反向遍历：O(N) (先找尾 O(N) + 遍历 O(N))
void traverse_backward(const DListInfo& list) {
    printf("Backward: ");
    // 必须先找到尾节点
    DNode* curr = get_tail_node(list);
    
    while (curr != nullptr) {
        printf("%d ", curr->data);
        curr = curr->prev;
    }
    printf("\n");
}

void clear_list(DListInfo& list) {
    DNode* curr = list.head;
    while (curr != nullptr) {
        DNode* next_node = curr->next;
        delete curr;
        curr = next_node;
    }
    list.head = nullptr;
    list.size = 0;
}

int main() {
    DListInfo myList;
    init_list(myList);

    cout << "=== Testing No-Tail Doubly Linked List ===" << endl;

    // 1. 头插 (O(1))
    cout << "Push Front: 5, 3, 1" << endl;
    push_front(myList, 1);
    push_front(myList, 3);
    push_front(myList, 5);
    // 逻辑: 5 <-> 3 <-> 1
    traverse_forward(myList);

    // 2. 尾插 (O(N) - 性能下降点)
    cout << "\nPush Back: 7, 9 (Note: O(N) operation)" << endl;
    push_back(myList, 7);
    push_back(myList, 9);
    // 逻辑: 5 <-> 3 <-> 1 <-> 7 <-> 9
    traverse_forward(myList);

    // 3. 反向遍历 (需要先找尾)
    cout << "\nTraverse Backward:" << endl;
    traverse_backward(myList);

    // 4. 中间插入
    cout << "\nInsert 4 after 3:" << endl;
    DNode* node3 = find_node(myList, 3);
    if (node3) insert_after(myList, node3, 4);
    traverse_forward(myList);

    // 5. 删除尾节点 (不需要维护 tail 指针，逻辑更简单)
    cout << "\nDelete Tail (9):" << endl;
    remove_node(myList, 9);
    traverse_forward(myList);
    traverse_backward(myList);

    // 6. 删除头节点
    cout << "\nDelete Head (5):" << endl;
    remove_node(myList, 5);
    traverse_forward(myList);

    clear_list(myList);
    cout << "\nList cleared." << endl;

    return 0;
}
