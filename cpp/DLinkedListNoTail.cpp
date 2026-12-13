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
 * @brief 双向链表控制结构体 (无尾指针版本)
 * 
 * 仅维护头指针和大小。
 * 注意：由于没有 tail 指针，尾插法和反向遍历的效率会降低至 O(n)。
 */
struct DLinkedList {
    DNode* head;    // 头指针：指向第一个节点
    // DNode* tail; // 已移除
    int size;       // 大小：记录链表中节点的总数
};

/**
 * @brief 初始化链表
 */
void initList(DLinkedList* list) {
    list->head = nullptr; 
    // list->tail = nullptr; // 已移除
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
 * 从头节点开始，沿着 next 指针逐个访问。
 */
void traverseForward(DLinkedList* list) {
    DNode* curr = list->head;
    cout << "List (Forward): ";
    
    while (curr != nullptr) {
        cout << curr->data << " ";
        curr = curr->next;
    }
    cout << endl;
}

/**
 * @brief 反向遍历链表 (无 tail 指针版本)
 * 
 * 由于没有 tail 指针，必须先从头遍历找到最后一个节点，然后再向前遍历。
 * 时间复杂度: O(n) 用于找尾 + O(n) 用于遍历 = O(n)
 */
void traverseBackward(DLinkedList* list) {
    cout << "List (Backward): ";
    
    if (list->head == nullptr) {
        cout << endl;
        return;
    }

    // 1. 先找到尾节点
    DNode* curr = list->head;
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
    DNode* curr = list->head;
    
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
 * 时间复杂度: O(1)
 */
void insertAtHead(DLinkedList* list, int value) {
    DNode* newNode = createNode(value);
    
    if (list->head == nullptr) {
        // 链表为空，新节点即为头节点（也是唯一的节点）
        list->head = newNode;
        // 无 tail 指针，无需更新
    } else {
        // 链表非空
        newNode->next = list->head;
        list->head->prev = newNode;
        list->head = newNode;
    }
    
    list->size++;
}

/**
 * @brief 尾插法插入节点 (无 tail 指针版本)
 * 
 * 由于没有 tail 指针，必须从头遍历找到最后一个节点。
 * 时间复杂度: O(n)
 */
void insertAtTail(DLinkedList* list, int value) {
    DNode* newNode = createNode(value);
    
    if (list->head == nullptr) {
        // 链表为空
        list->head = newNode;
    } else {
        // 1. 遍历找到最后一个节点
        DNode* curr = list->head;
        while (curr->next != nullptr) {
            curr = curr->next;
        }
        
        // 2. 执行插入
        newNode->prev = curr;
        curr->next = newNode;
        // 无 tail 指针，无需更新
    }
    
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
    // 如果 pos->next 为 nullptr，说明 pos 原本是尾节点。
    // 在有 tail 的版本中需要更新 tail，但在无 tail 版本中无需操作。
    
    pos->next = newNode;
    
    list->size++;
}

/**
 * @brief 删除指定值的节点
 */
bool deleteNode(DLinkedList* list, int value) {
    DNode* curr = search(list, value);
    
    if (curr == nullptr) {
        return false; 
    }
    
    // 修复前驱链接
    if (curr->prev != nullptr) {
        curr->prev->next = curr->next;
    } else {
        // 删除的是头节点
        list->head = curr->next;
    }
    
    // 修复后继链接
    if (curr->next != nullptr) {
        curr->next->prev = curr->prev;
    } 
    // 如果 curr->next 为 nullptr，说明删除的是尾节点。
    // 在有 tail 的版本中需要更新 tail，但在无 tail 版本中无需操作。
    
    delete curr;
    list->size--;
    return true;
}

/**
 * @brief 清空链表
 */
void clearList(DLinkedList* list) {
    DNode* curr = list->head;
    
    while (curr != nullptr) {
        DNode* next = curr->next;
        delete curr;
        curr = next;
    }
    
    list->head = nullptr;
    // list->tail = nullptr; // 已移除
    list->size = 0;
}

/**
 * @brief 反转链表 (无 tail 指针版本)
 * 
 * 只需交换每个节点的指针方向。
 * 由于没有 tail 变量，不需要交换 head 和 tail 的值。
 * 但是，反转后原来的 head 变成了尾，原来的尾变成了 head。
 * 我们需要将 list->head 指向原来的尾节点（即现在的头节点）。
 */
void reverseList(DLinkedList* list) {
    if (list->head == nullptr) {
        return;
    }
    
    DNode* curr = list->head;
    DNode* temp = nullptr;
    
    // 记录新的头节点（即当前的尾节点），以便最后更新 list->head
    // 我们需要先找到当前的尾节点，或者在遍历过程中记录最后一个处理的节点
    DNode* newHead = nullptr;

    // 遍历交换每个节点的指针方向
    while (curr != nullptr) {
        // 记录当前节点作为潜在的新头（因为它将是遍历到的最后一个节点）
        newHead = curr;

        // 交换 prev 和 next
        temp = curr->prev;
        curr->prev = curr->next;
        curr->next = temp;
        
        // 移动到下一个节点（注意：next 已经变成了原来的 prev）
        curr = curr->prev; 
    }
    
    // 更新链表的头指针为新的头节点
    list->head = newHead;
}

int main() {
    // 声明链表对象
    DLinkedList myList;
    initList(&myList); // 初始化
    
    cout << "--- Testing Insertions ---" << endl;
    // 测试尾插: 10, 20 (注意：现在是 O(n) 操作)
    insertAtTail(&myList, 10);
    insertAtTail(&myList, 20);
    // 测试头插: 5 -> 10 -> 20
    insertAtHead(&myList, 5);
    
    cout << "Initial List:" << endl;
    traverseForward(&myList); // 预期: 5 10 20
    traverseBackward(&myList); // 预期: 20 10 5
    
    cout << "\n--- Testing Search and InsertAfter ---" << endl;
    // 测试搜索
    DNode* found = search(&myList, 10);
    if (found) {
        cout << "Found 10, inserting 15 after it." << endl;
        insertAfter(&myList, found, 15); 
        // 预期链表: 5 <-> 10 <-> 15 <-> 20
    }
    
    traverseForward(&myList);
    traverseBackward(&myList);
    
    cout << "\n--- Testing Deletion ---" << endl;
    cout << "Deleting 5 (Head)..." << endl;
    deleteNode(&myList, 5); // 删除头节点
    traverseForward(&myList); // 预期: 10 15 20
    
    cout << "Deleting 15 (Middle node)..." << endl;
    deleteNode(&myList, 15);
    traverseForward(&myList);  // 预期: 10 20

    // 重新查找 10，因为之前的 found 指针可能仍然有效，但为了逻辑严谨重新搜一次
    found = search(&myList, 10);
    if(found) {
        cout << "Inserting 15 after 10 again." << endl;
        insertAfter(&myList, found, 15);  
        traverseForward(&myList); // 预期: 10 15 20
    }
    
    cout << "Deleting 20 (Tail)..." << endl;
    deleteNode(&myList, 20); // 删除尾节点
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
    // 清理内存
    clearList(&myList);
    cout << "List cleared successfully." << endl;
    
    return 0;
}
