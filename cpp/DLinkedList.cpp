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
 * @brief 双向循环链表控制结构体 (带哨兵头节点版本)
 * 
 * 修改点：
 * 1. list->head 始终指向一个哨兵节点，永不指向 nullptr。
 * 2. 哨兵节点不存储有效数据。
 */
struct DCircularList {
    DNode* head;    // 哨兵头指针
    int size;       // 大小：记录链表中有效节点的总数
};

/**
 * @brief 创建新节点 (保持不变)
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
 * @brief 初始化链表
 * 
 * 修改点：创建一个哨兵节点，并使其首尾相接指向自己。
 */
void initList(DCircularList* list) {
    list->head = createNode(0); // 创建哨兵节点，数据域任意（设为0）
    list->head->next = list->head;
    list->head->prev = list->head;
    list->size = 0;       
}



/**
 * @brief 正向遍历链表
 * 
 * 修改点：从 head->next 开始，直到回到 head 停止。
 */
void traverseForward(DCircularList* list) {
    DNode* curr = list->head->next; // 从第一个有效节点开始
    cout << "List (Forward): ";
    
    while (curr != list->head) {
        cout << curr->data << " ";
        curr = curr->next;
    }
    
    if (list->size == 0) {
        cout << "(Empty)";
    }
    cout << endl;
}

/**
 * @brief 反向遍历链表
 * 
 * 修改点：从 head->prev (尾节点) 开始，直到回到 head 停止。
 */
void traverseBackward(DCircularList* list) {
    cout << "List (Backward): ";
    
    DNode* curr = list->head->prev; // 从尾节点开始
    
    while (curr != list->head) {
        cout << curr->data << " ";
        curr = curr->prev;
    }

    if (list->size == 0) {
        cout << "(Empty)";
    }
    cout << endl;
}

/**
 * @brief 搜索节点
 * 
 * 修改点：循环条件改为 curr != list->head。
 */
DNode* search(DCircularList* list, int value) {
    DNode* curr = list->head->next;
    
    while (curr != list->head) {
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
 * 修改点：逻辑简化，统一在 head 之后插入。
 */
void insertAtHead(DCircularList* list, int value) {
    DNode* newNode = createNode(value);
    
    // 1. 找到当前的第一个有效节点 (oldFirst)
    DNode* oldFirst = list->head->next;
    
    // 2. 插入新节点到 head 和 oldFirst 之间
    newNode->prev = list->head;
    newNode->next = oldFirst;
    
    // 3. 更新周围节点的链接
    list->head->next = newNode;
    oldFirst->prev = newNode;
    
    list->size++;
}

/**
 * @brief 尾插法插入节点
 * 
 * 修改点：逻辑简化，统一在 head 之前插入（即 tail 之后）。
 */
void insertAtTail(DCircularList* list, int value) {
    DNode* newNode = createNode(value);
    
    // 1. 找到当前的尾节点
    DNode* tail = list->head->prev;
    
    // 2. 插入新节点到 tail 和 head 之间
    newNode->prev = tail;
    newNode->next = list->head;
    
    // 3. 更新周围节点的链接
    tail->next = newNode;
    list->head->prev = newNode;
    
    list->size++;
}

/**
 * @brief 在指定节点后插入
 * 
 * 修改点：逻辑保持不变，因为 pos 不会是 nullptr（除非用户传错）。
 */
void insertAfter(DCircularList* list, DNode* pos, int value) {
    if (pos == nullptr) {
        return; 
    } 
    
    DNode* newNode = createNode(value);
    
    DNode* nextNode = pos->next;
    
    // 插入新节点
    newNode->prev = pos;
    newNode->next = nextNode;
    
    // 修复周围节点
    pos->next = newNode;
    nextNode->prev = newNode;
    
    list->size++;
}

/**
 * @brief 删除指定值的节点
 * 
 * 修改点：不需要检查删除后链表是否为空，因为始终有 head 哨兵。
 */
bool deleteNode(DCircularList* list, int value) {
    DNode* curr = search(list, value);
    
    if (curr == nullptr) {
        return false; 
    }
    
    // 1. 修复前驱和后继的链接
    curr->prev->next = curr->next;
    curr->next->prev = curr->prev;
    
    // 2. 删除节点
    delete curr;
    list->size--;
    return true;
}

/**
 * @brief 清空链表
 * 
 * 修改点：遍历删除所有有效节点，保留 head 哨兵。
 */
void clearList(DCircularList* list) {
    DNode* curr = list->head->next;
    
    // 遍历直到回到 head
    while (curr != list->head) {
        DNode* next = curr->next;
        delete curr;
        curr = next;
    }
    
    // 重置 head 的链接指向自己
    list->head->next = list->head;
    list->head->prev = list->head;
    list->size = 0;
}

/**
 * @brief 反转链表 (修正版)
 * 
 * 修正点：
 * 1. 在交换指针前，先保存下一个节点的引用。
 * 2. 正确处理哨兵节点的 next 和 prev 指向。
 */
void reverseList(DCircularList* list) {
    if (list->size == 0) {
        return;
    }
    
    // 记录原来的首节点，反转后它将变成尾节点
    DNode* oldFirst = list->head->next;
    
    DNode* curr = oldFirst;
    DNode* temp = nullptr;
    
    // 遍历所有有效节点
    // 注意：我们需要遍历一圈回到 oldFirst
    do {
        // 1. 【关键修正】在交换之前，先保存原来的 prev。
        // 因为交换后 curr->next 会变成原来的 prev，我们需要用它来移动指针。
        DNode* nextNode = curr->prev;
        
        // 2. 交换 prev 和 next 指针
        temp = curr->prev;
        curr->prev = curr->next;
        curr->next = temp;
        
        // 3. 移动到下一个节点
        curr = nextNode;
        
    } while (curr != oldFirst);
    
    // 4. 更新哨兵节点的链接
    // 反转后，oldFirst 变成了尾节点，所以 head->prev 指向它
    list->head->prev = oldFirst;
    // 反转后，oldFirst->prev (即原来的头节点的前一个，也就是原来的尾) 变成了首节点
    // 所以 head->next 指向 oldFirst->prev
    list->head->next = oldFirst->prev;
}

int main() {
    // 声明链表对象
    DCircularList myList;
    initList(&myList); // 初始化 (创建哨兵节点)
    
    cout << "--- Testing Insertions ---" << endl;
    // 测试尾插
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

    // 重新查找 10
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
    // 清理内存 (保留哨兵节点)
    clearList(&myList);
    cout << "List cleared successfully." << endl;
    
    return 0;
}
