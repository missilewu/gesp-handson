#include <iostream>   // 用于 cout, cerr, endl
#include <cstdlib>    // 用于 exit()

using namespace std;

/**
 * @brief 双向链表节点结构体
 */
struct DNode {
    int data;       // 数据域
    DNode* prev;    // 前驱指针
    DNode* next;    // 后继指针
};

/**
 * @brief 双向链表控制结构体
 */
struct DLinkedList {
    DNode* head;    // 头指针：指向哨兵节点（Dummy Node）
    int size;       // 大小：记录链表中实际数据节点的总数
};

/**
 * @brief 初始化链表
 * 
 * 关键修改：分配一个哨兵节点，而不是将 head 设为 nullptr。
 */
void initList(DLinkedList* list) {
    // 1. 创建哨兵节点
    list->head = new(std::nothrow) DNode;
    if (!list->head) {
        cerr << "Memory allocation failed for head node" << endl;
        exit(1);
    }

    // 2. 初始化哨兵节点
    list->head->data = 0;       // 哨兵节点的数据通常不使用
    list->head->prev = nullptr; // 哨兵节点的前驱始终为空
    list->head->next = nullptr; // 初始时后继为空（链表为空）
    
    list->size = 0;       
}

/**
 * @brief 创建新节点
 */
DNode* createNode(int value) {
    DNode* newNode = new(std::nothrow) DNode;
    
    if (!newNode) {
        cerr << "Memory allocation failed" << endl;
        exit(1);
    }
    
    newNode->data = value;
    newNode->prev = nullptr;
    newNode->next = nullptr;
    
    return newNode;
}

/**
 * @brief 正向遍历链表
 * 
 * 修改：从 head->next 开始遍历，跳过哨兵节点。
 */
void traverseForward(DLinkedList* list) {
    // 从第一个实际数据节点开始
    DNode* curr = list->head->next; 
    
    cout << "List (Forward): ";
    
    while (curr != nullptr) {
        cout << curr->data << " ";
        curr = curr->next;
    }
    cout << endl;
}

/**
 * @brief 反向遍历链表
 * 
 * 逻辑：先找到尾节点，再向前遍历。
 */
void traverseBackward(DLinkedList* list) {
    cout << "List (Backward): ";
    
    // 如果 head->next 为空，说明链表无数据
    if (list->head->next == nullptr) {
        cout << endl;
        return;
    }

    // 1. 先找到尾节点
    DNode* curr = list->head->next; // 从头节点的下一个开始找
    while (curr->next != nullptr) {
        curr = curr->next;
    }
    
    // 2. 从尾节点向前遍历
    while (curr != nullptr) {
        cout << curr->data << " ";
        curr = curr->prev;
    }
    cout << endl;
}

/**
 * @brief 搜索节点
 */
DNode* search(DLinkedList* list, int value) {
    // 从第一个实际数据节点开始搜索
    DNode* curr = list->head->next;
    
    while (curr != nullptr) {
        if (curr->data == value) {
            return curr;
        }
        curr = curr->next;
    }
    
    return nullptr;
}

/**
 * @brief 头插法插入节点
 * 
 * 修改：始终插入在 head 和 head->next 之间。无需判断空表。
 */
void insertAtHead(DLinkedList* list, int value) {
    DNode* newNode = createNode(value);
    
    // 1. 新节点指向原第一个节点 (head->next)
    newNode->next = list->head->next;
    
    // 2. 新节点的前驱指向哨兵节点
    newNode->prev = list->head;
    
    // 3. 如果原链表不为空，原第一个节点的前驱指向新节点
    if (list->head->next != nullptr) {
        list->head->next->prev = newNode;
    }
    
    // 4. 哨兵节点的 next 指向新节点
    list->head->next = newNode;
    
    list->size++;
}

/**
 * @brief 尾插法插入节点
 */
void insertAtTail(DLinkedList* list, int value) {
    DNode* newNode = createNode(value);
    
    // 寻找尾节点。注意：从 head 开始找，这样即使链表为空（head->next 为 null）也能处理
    DNode* curr = list->head;
    while (curr->next != nullptr) {
        curr = curr->next;
    }
    
    // 此时 curr 是尾节点（或者是哨兵节点，如果链表为空）
    // 执行插入
    newNode->prev = curr;
    curr->next = newNode;
    
    list->size++;
}

/**
 * @brief 在指定节点后插入
 */
void insertAfter(DLinkedList* list, DNode* pos, int value) {
    if (pos == nullptr) {
        return; 
    } 
    
    DNode* newNode = createNode(value);
    
    newNode->next = pos->next;
    newNode->prev = pos;
    
    if (pos->next != nullptr) {
        pos->next->prev = newNode;
    } 
    
    pos->next = newNode;
    
    list->size++;
}

/**
 * @brief 删除指定值的节点
 * 
 * 修改：利用哨兵节点特性，删除第一个节点时逻辑更统一。
 */
bool deleteNode(DLinkedList* list, int value) {
    DNode* curr = search(list, value);
    
    if (curr == nullptr) {
        return false; 
    }
    
    // 修复前驱链接
    // 注意：因为有哨兵节点，curr->prev 永远不会是 nullptr（至少指向 head）
    curr->prev->next = curr->next;
    
    // 修复后继链接
    if (curr->next != nullptr) {
        curr->next->prev = curr->prev;
    }
    
    delete curr;
    list->size--;
    return true;
}

/**
 * @brief 清空链表
 */
void clearList(DLinkedList* list) {
    DNode* curr = list->head->next; // 从第一个数据节点开始删除
    
    while (curr != nullptr) {
        DNode* next = curr->next;
        delete curr;
        curr = next;
    }
    
    // 重置哨兵节点的指针
    list->head->next = nullptr;
    list->head->prev = nullptr;
    list->size = 0;
}


// 反转链表（不动 Dummy）
void reverseList(DLinkedList* list) {
    DNode* curr = list->head->next;
    if (!curr) return;  // 空链表

    DNode* prev = nullptr;
    DNode* next = nullptr;

    // 反转有效节点（不包括 Dummy）
    while (curr != nullptr) {
        next = curr->next;
        curr->next = prev;
        curr->prev = next;
        prev = curr;
        curr = next;
    }

    // prev 现在是新的头节点
    list->head->next = prev;
    prev->prev = list->head;
}

int main() {
    DLinkedList myList;
    initList(&myList); // 初始化（创建哨兵节点）
    
    cout << "--- Testing Insertions ---" << endl;
    // 测试尾插
    insertAtTail(&myList, 10);
    insertAtTail(&myList, 20);
    // 测试头插
    insertAtHead(&myList, 5);
    
    cout << "Initial List:" << endl;
    traverseForward(&myList); // 预期: 5 10 20
    traverseBackward(&myList); // 预期: 20 10 5
    
    cout << "\n--- Testing Search and InsertAfter ---" << endl;
    DNode* found = search(&myList, 10);
    if (found) {
        cout << "Found 10, inserting 15 after it." << endl;
        insertAfter(&myList, found, 15); 
    }
    
    traverseForward(&myList); // 预期: 5 10 15 20
    traverseBackward(&myList); // 预期: 20 15 10 5
    
    cout << "\n--- Testing Deletion ---" << endl;
    cout << "Deleting 5 (Head)..." << endl;
    deleteNode(&myList, 5); 
    traverseForward(&myList); // 预期: 10 15 20
    
    cout << "Deleting 15 (Middle node)..." << endl;
    deleteNode(&myList, 15);
    traverseForward(&myList);  // 预期: 10 20

    found = search(&myList, 10);
    if(found) {
        cout << "Inserting 15 after 10 again." << endl;
        insertAfter(&myList, found, 15);  
        traverseForward(&myList); // 预期: 10 15 20
    }
    
    cout << "Deleting 20 (Tail)..." << endl;
    deleteNode(&myList, 20); 
    traverseForward(&myList); // 预期: 10 15
    traverseBackward(&myList); // 预期: 15 10
    
    cout << "\n--- Testing Reverse ---" << endl;
    cout << "Reversing list..." << endl;
    reverseList(&myList);
    
    cout << "Forward traversal after reverse:" << endl;
    traverseForward(&myList);   // 预期: 15 10
    
    cout << "Backward traversal after reverse:" << endl;
    traverseBackward(&myList);  // 预期: 10 15
    
    cout << "\n--- Cleaning Up ---" << endl;
    clearList(&myList);
    cout << "List cleared successfully." << endl;
    
    // 注意：通常不需要 delete list->head，除非你要销毁整个链表结构体本身
    // delete myList.head; 
    
    return 0;
}
