#include <iostream>
#include <cstdlib>

using namespace std;

// --- 常量定义 ---
const int MAX_SIZE = 100; // 静态数组的最大容量
const int NIL = -1;       // 用 -1 表示空指针 (nullptr)

/**
 * @brief 静态节点结构体
 * 
 * 将指针替换为整型下标。
 */
struct DNode {
    int data;       // 数据域
    int prev;       // 前驱下标：指向数组中的索引，-1 表示无
    int next;       // 后继下标：指向数组中的索引，-1 表示无
};

/**
 * @brief 静态双向链表控制结构体
 */
struct DLinkedList {
    int head;       // 头节点下标
    int tail;       // 尾节点下标
    int size;       // 当前节点数量
    int freeHead;   // 空闲链表的头下标（用于管理可用空间）
};

// --- 全局静态内存池 ---
// 相当于堆内存，但在编译时分配
DNode pool[MAX_SIZE]; 

/**
 * @brief 初始化空闲链表
 * 
 * 将所有数组位置串联起来，形成一个空闲链表，以便后续分配。
 * 0 -> 1 -> 2 -> ... -> MAX_SIZE-1 -> NIL
 */
void initFreeList(DLinkedList* list) {
    for (int i = 0; i < MAX_SIZE - 1; i++) {
        pool[i].next = i + 1; // 每个节点的 next 指向下一个空闲位置
    }
    pool[MAX_SIZE - 1].next = NIL; // 最后一个节点指向 NIL
    list->freeHead = 0; // 空闲链表从头开始
}

/**
 * @brief 初始化链表
 * 
 * @param list 指向链表结构体的指针
 */
void initList(DLinkedList* list) {
    list->head = NIL;
    list->tail = NIL;
    list->size = 0;
    initFreeList(list); // 初始化内存池管理
}

/**
 * @brief 分配节点 (模拟 new)
 * 
 * 从空闲链表中取出一个节点。
 * @param list 指向链表结构体的指针
 * @return 可用的数组下标，如果内存满则返回 NIL
 */
int allocateNode(DLinkedList* list) {
    if (list->freeHead == NIL) {
        cerr << "Error: Memory Pool Overflow (Array Full)" << endl;
        exit(1);
    }
    
    // 取出空闲链表的第一个节点
    int newNodeIndex = list->freeHead;
    
    // 更新空闲链表头指针，指向下一个空闲节点
    list->freeHead = pool[newNodeIndex].next;
    
    // 初始化新节点的数据（可选，为了安全）
    pool[newNodeIndex].prev = NIL;
    pool[newNodeIndex].next = NIL;
    
    return newNodeIndex;
}

/**
 * @brief 回收节点 (模拟 delete)
 * 
 * 将不用的节点归还到空闲链表中。
 * @param list 指向链表结构体的指针
 * @param index 要回收的节点下标
 */
void freeNode(DLinkedList* list, int index) {
    if (index == NIL) return;
    
    // 将该节点插入到空闲链表的头部
    pool[index].next = list->freeHead;
    list->freeHead = index;
}

/**
 * @brief 正向遍历链表
 * 
 * @param list 指向链表结构体的指针
 */
void traverseForward(DLinkedList* list) {
    int curr = list->head; // 从 head 下标开始
    cout << "List (Forward): ";
    
    while (curr != NIL) {
        cout << pool[curr].data << " ";
        curr = pool[curr].next; // 移动到下一个下标
    }
    cout << endl;
}

/**
 * @brief 反向遍历链表
 * 
 * @param list 指向链表结构体的指针
 */
void traverseBackward(DLinkedList* list) {
    int curr = list->tail; // 从 tail 下标开始
    cout << "List (Backward): ";
    
    while (curr != NIL) {
        cout << pool[curr].data << " ";
        curr = pool[curr].prev; // 移动到前一个下标
    }
    cout << endl;
}

/**
 * @brief 搜索节点
 * 
 * @param list 指向链表结构体的指针
 * @param value 要查找的值
 * @return 找到则返回节点下标，否则返回 NIL
 */
int search(DLinkedList* list, int value) {
    int curr = list->head;
    
    while (curr != NIL) {
        if (pool[curr].data == value) {
            return curr;
        }
        curr = pool[curr].next;
    }
    
    return NIL;
}

/**
 * @brief 头插法插入节点
 * 
 * @param list 指向链表结构体的指针
 * @param value 要插入的值
 */
void insertAtHead(DLinkedList* list, int value) {
    int newNode = allocateNode(list); // 模拟 new
    pool[newNode].data = value;
    
    if (list->head == NIL) {
        // 链表为空
        list->head = newNode;
        list->tail = newNode;
    } else {
        // 链表非空
        pool[newNode].next = list->head;
        pool[list->head].prev = newNode;
        list->head = newNode;
    }
    
    list->size++;
}

/**
 * @brief 尾插法插入节点
 * 
 * @param list 指向链表结构体的指针
 * @param value 要插入的值
 */
void insertAtTail(DLinkedList* list, int value) {
    int newNode = allocateNode(list); // 模拟 new
    pool[newNode].data = value;
    
    if (list->tail == NIL) {
        // 链表为空
        list->head = newNode;
        list->tail = newNode;
    } else {
        // 链表非空
        pool[newNode].prev = list->tail;
        pool[list->tail].next = newNode;
        list->tail = newNode;
    }
    
    list->size++;
}

/**
 * @brief 在指定节点后插入
 * 
 * @param list 指向链表结构体的指针
 * @param posIndex 参考节点的下标
 * @param value 要插入的值
 */
void insertAfter(DLinkedList* list, int posIndex, int value) {
    if (posIndex == NIL) {
        return; 
    } 
    
    int newNode = allocateNode(list);
    pool[newNode].data = value;
    
    // 1. 新节点的 next 指向 pos 的下一个节点
    pool[newNode].next = pool[posIndex].next;
    // 2. 新节点的 prev 指向 pos
    pool[newNode].prev = posIndex;
    
    // 3. 如果 pos 不是最后一个节点
    if (pool[posIndex].next != NIL) {
        pool[pool[posIndex].next].prev = newNode;
    } else {
        // 特殊情况：pos 是尾节点
        list->tail = newNode;
    }
    
    // 4. pos 的 next 指向新节点
    pool[posIndex].next = newNode;
    
    list->size++;
}

/**
 * @brief 删除指定值的节点
 * 
 * @param list 指向链表结构体的指针
 * @param value 要删除的值
 * @return 删除成功返回 true，未找到返回 false
 */
bool deleteNode(DLinkedList* list, int value) {
    int curr = search(list, value);
    
    if (curr == NIL) {
        return false; 
    }
    
    // --- 修复前驱链接 ---
    if (pool[curr].prev != NIL) {
        pool[pool[curr].prev].next = pool[curr].next;
    } else {
        list->head = pool[curr].next;
    }
    
    // --- 修复后继链接 ---
    if (pool[curr].next != NIL) {
        pool[pool[curr].next].prev = pool[curr].prev;
    } else {
        list->tail = pool[curr].prev;
    }
    
    // 释放内存 (模拟 delete)
    freeNode(list, curr);
    
    list->size--;
    return true;
}

/**
 * @brief 清空链表
 * 
 * @param list 指向链表结构体的指针
 */
void clearList(DLinkedList* list) {
    int curr = list->head;
    
    while (curr != NIL) {
        int next = pool[curr].next; // 保存下一个
        freeNode(list, curr);       // 归还到空闲池
        curr = next;
    }
    
    list->head = NIL;
    list->tail = NIL;
    list->size = 0;
    // 注意：这里不需要重新 initFreeList，因为 freeNode 已经把节点加回去了
}

/**
 * @brief 反转链表
 * 
 * @param list 指向链表结构体的指针
 */
void reverseList(DLinkedList* list) {
    if (list->head == NIL) {
        return;
    }
    
    int curr = list->head;
    int temp;
    
    // 1. 交换头尾记录
    temp = list->head;
    list->head = list->tail;
    list->tail = temp;
    
    // 2. 交换每个节点的指针
    while (curr != NIL) {
        temp = pool[curr].prev;
        pool[curr].prev = pool[curr].next;
        pool[curr].next = temp;
        
        // 移动：因为指针交换了，prev 指向原来的 next
        curr = pool[curr].prev; 
    }
}

int main() {
    DLinkedList myList;
    initList(&myList);
    
    cout << "--- Testing Static Array List ---" << endl;
    
    // 测试插入
    insertAtTail(&myList, 10);
    insertAtTail(&myList, 20);
    insertAtHead(&myList, 5);
    
    cout << "Initial List:" << endl;
    traverseForward(&myList); // 5 10 20
    traverseBackward(&myList); // 20 10 5
    
    cout << "\n--- Testing Search and InsertAfter ---" << endl;
    int found = search(&myList, 10);
    if (found != NIL) {
        cout << "Found 10 at index " << found << ", inserting 15." << endl;
        insertAfter(&myList, found, 15); 
    }
    traverseForward(&myList); // 5 10 15 20
    
    cout << "\n--- Testing Deletion ---" << endl;
    cout << "Deleting 5 (Head)..." << endl;
    deleteNode(&myList, 5);
    traverseForward(&myList); // 10 15 20
    
    cout << "Deleting 20 (Tail)..." << endl;
    deleteNode(&myList, 20);
    traverseForward(&myList); // 10 15
    
    cout << "\n--- Testing Reverse ---" << endl;
    reverseList(&myList);
    traverseForward(&myList); // 15 10
    traverseBackward(&myList); // 10 15
    
    cout << "\n--- Cleaning Up ---" << endl;
    clearList(&myList);
    cout << "List cleared." << endl;
    
    return 0;
}
