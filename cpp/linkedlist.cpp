#include <iostream>
using namespace std;

// --- 0. 定义结构体 ---
struct Node {
    int data;
    Node* next;
    // 构造函数，默认值为0
    Node(int val = 0) : data(val), next(nullptr) {}
};

typedef Node* LinkedList; 

// --- 1. 初始化链表 (创建头结点) ---
// 这一步至关重要，创建一个不存有效数据的头结点
LinkedList initList() {
    Node* head = new Node(0); // 数据域可以是任意值，通常设为0或-1
    head->next = nullptr;
    return head;
}

// --- 2. 遍历 (Traversal) ---
// 注意：从 head->next 开始，跳过头结点
void traverse(LinkedList head) {
    // 检查头结点是否存在（理论上应该始终存在）
    if (head == nullptr) {
        cout << "Error: List header is missing." << endl;
        return;
    }

    Node* curr = head->next; // 从第一个有效节点开始
    
    if (curr == nullptr) {
        cout << "List is empty." << endl;
        return;
    }

    cout << "List: ";
    while (curr != nullptr) {
        cout << curr->data << " -> ";
        curr = curr->next;
    }
    cout << "NULL" << endl;
}

// --- 3. 搜索 (Search) ---
// 同样从 head->next 开始搜索
Node* search(LinkedList head, int target) {
    if (head == nullptr) return nullptr;
    
    Node* curr = head->next; // 【关键修改】
    while (curr != nullptr) {
        if (curr->data == target) {
            return curr;
        }
        curr = curr->next;
    }
    return nullptr;
}

// --- 4. 头部插入 (Insert at Head) ---
// 【重大简化】不需要修改 head 指针本身，只需要修改 head->next
// 参数不需要引用了，因为 head 指针本身的地址没变，变的是它指向的内容
void insertAtHead(LinkedList head, int val) {
    if (head == nullptr) return; // 防御性编程

    Node* newNode = new Node(val);
    // 1. 新节点指向原来的第一个有效节点
    newNode->next = head->next;
    // 2. 头结点指向新节点
    head->next = newNode;
}

// --- 5. 尾部插入 (Insert at Tail) ---
// 同样不需要修改 head 指针本身
void insertAtTail(LinkedList head, int val) {
    if (head == nullptr) return;

    Node* newNode = new Node(val);
    Node* curr = head; // 从头结点开始找，因为如果链表空，curr就是head
    
    // 找到最后一个节点 (next 为 nullptr 的节点)
    while (curr->next != nullptr) {
        curr = curr->next;
    }
    curr->next = newNode;
}

// --- 6. 指定位置插入 (Insert after a specific node) ---
// 逻辑不变，但在有头链表中，在“第0个位置”（即头结点后）插入就是头插
void insertAfter(Node* prevNode, int val) {
    if (prevNode == nullptr) {
        cout << "Error: Previous node cannot be nullptr." << endl;
        return;
    }
    Node* newNode = new Node(val);
    newNode->next = prevNode->next;
    prevNode->next = newNode;
}

// --- 7. 删除节点 (Delete by value) ---
// 【重大简化】无需单独处理“删除头节点”的情况
// 统一逻辑：寻找目标节点的前驱。如果是第一个有效节点，其前驱就是头结点。
bool deleteNode(LinkedList head, int target) {
    if (head == nullptr || head->next == nullptr) return false;

    Node* curr = head; // 从头结点开始找前驱
    
    // 寻找前驱节点：我们要让 curr 停在 target 的前一个节点
    // 如果 target 是第一个有效节点，curr 最终会停在 head (头结点)
    while (curr->next != nullptr && curr->next->data != target) {
        curr = curr->next;
    }

    // 如果找到了目标节点 (curr->next 就是目标)
    if (curr->next != nullptr) {
        Node* temp = curr->next;
        curr->next = curr->next->next; // 跳过目标节点
        delete temp;
        return true;
    }

    return false; // 未找到
}

// --- 8. 反转链表 (Reverse) ---
// 反转的是 head->next 之后的部分
void reverseList(LinkedList head) {
    if (head == nullptr) return;

    Node* prev = nullptr;
    Node* curr = head->next; // 从第一个有效节点开始
    Node* nextTemp = nullptr;

    while (curr != nullptr) {
        nextTemp = curr->next;
        curr->next = prev;
        prev = curr;
        curr = nextTemp;
    }
    // 【关键】更新头结点的 next 指向新的首节点（原尾节点）
    head->next = prev;
}

// --- 9. 释放链表内存 (Clear) ---
// 记得最后也要删除头结点
void clearList(LinkedList& head) {
    if (head == nullptr) return;
    
    Node* curr = head; // 从头结点开始删
    while (curr != nullptr) {
        Node* temp = curr;
        curr = curr->next;
        delete temp;
    }
    head = nullptr; // 置空
}

// ================= 主函数测试 =================
int main() {
    //初始化时创建头结点，而不是 nullptr
    LinkedList myList = initList(); 

    cout << "--- 1. 头部插入测试 (5, 4, 3) ---" << endl;
    // 注意：这里不需要传引用了，因为 head 指针本身没变
    insertAtHead(myList, 3);
    insertAtHead(myList, 4);
    insertAtHead(myList, 5);
    traverse(myList); // 预期: 5 -> 4 -> 3

    cout << "\n--- 2. 尾部插入测试 (追加 6, 7) ---" << endl;
    insertAtTail(myList, 6);
    insertAtTail(myList, 7);
    traverse(myList); // 预期: 5 -> 4 -> 3 -> 6 -> 7

    cout << "\n--- 3. 搜索测试 (查找 4 和 9) ---" << endl;
    Node* found = search(myList, 4);
    if (found) cout << "Found 4: " << found->data << endl;
    else cout << "4 not found." << endl;

    cout << "\n--- 4. 插入测试 (在 4 后面插入 100) ---" << endl;
    Node* node4 = search(myList, 4);
    if (node4) {
        insertAfter(node4, 100);
        traverse(myList); 
    }

    cout << "\n--- 5. 删除测试 (重点：删除头节点 5) ---" << endl;
    // 在有头链表中，删除第一个元素不需要特殊代码，逻辑与删除中间元素一致
    if (deleteNode(myList, 5)) {
        cout << "Deleted 5 successfully." << endl;
        traverse(myList); // 预期: 4 -> 3 -> 100 -> 6 -> 7
    } 

    cout << "\n--- 继续删除 (删除 100, 删除不存在的 9) ---" << endl;
    deleteNode(myList, 100);
    traverse(myList);
    if (!deleteNode(myList, 9)) {
        cout << "Failed to delete 9 (not found)." << endl;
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
