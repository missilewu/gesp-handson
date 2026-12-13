#include <iostream>
using namespace std;

// --- 0. 定义结构体 ---
struct Node {
    int data;
    Node* next;
    // 构造函数
    Node(int val = 0) : data(val), next(nullptr) {}
};

typedef Node* CircularLinkedList; 

// --- 1. 初始化链表 (创建头结点) ---
CircularLinkedList initList() {
    Node* head = new Node(0); 
    // 【核心修改】循环链表的头结点 next 指向自己，形成空环
    head->next = head; 
    return head;
}

// --- 2. 遍历 (Traversal) ---
void traverse(CircularLinkedList head) {
    if (head == nullptr) {
        cout << "Error: List header is missing." << endl;
        return;
    }

    // 【核心修改】如果头结点的下一个是自己，说明链表为空
    if (head->next == head) {
        cout << "List is empty." << endl;
        return;
    }

    Node* curr = head->next; // 从第一个有效节点开始
    
    cout << "List: ";
    // 【核心修改】终止条件是回到头结点，而不是遇到 nullptr
    while (curr != head) {
        cout << curr->data << " -> ";
        curr = curr->next;
    }
    cout << "(Head)" << endl; // 表示回到了头
}

// --- 3. 搜索 (Search) ---
Node* search(CircularLinkedList head, int target) {
    if (head == nullptr) return nullptr;
    
    // 如果是空表，直接返回
    if (head->next == head) return nullptr;

    Node* curr = head->next; 
    // 【核心修改】只要没转回一圈回到头结点，就继续找
    while (curr != head) {
        if (curr->data == target) {
            return curr;
        }
        curr = curr->next;
    }
    return nullptr;
}

// --- 4. 头部插入 (Insert at Head) ---
// 逻辑与单向链表几乎一致，因为 head->next 始终存在（至少指向 head）
void insertAtHead(CircularLinkedList head, int val) {
    if (head == nullptr) return;

    Node* newNode = new Node(val);
    // 1. 新节点指向原来的第一个有效节点（如果是空表，这里指向 head）
    newNode->next = head->next;
    // 2. 头结点指向新节点
    head->next = newNode;
}

// --- 5. 尾部插入 (Insert at Tail) ---
void insertAtTail(CircularLinkedList head, int val) {
    if (head == nullptr) return;

    Node* newNode = new Node(val);
    Node* curr = head; 
    
    // 【核心修改】找尾部的条件：next 指向 head 的节点是尾节点
    while (curr->next != head) {
        curr = curr->next;
    }
    
    // 插入新节点
    curr->next = newNode;
    // 【核心修改】新节点必须指回头结点，维持循环
    newNode->next = head;
}

// --- 6. 指定位置插入 (Insert after a specific node) ---
void insertAfter(Node* prevNode, int val) {
    if (prevNode == nullptr) {
        cout << "Error: Previous node cannot be nullptr." << endl;
        return;
    }
    Node* newNode = new Node(val);
    // 逻辑通用，无论 prevNode 是中间节点还是尾节点都适用
    newNode->next = prevNode->next;
    prevNode->next = newNode;
}

// --- 7. 删除节点 (Delete by value) ---
bool deleteNode(CircularLinkedList head, int target) {
    if (head == nullptr) return false;
    // 判空
    if (head->next == head) return false;

    Node* curr = head; 
    
    // 寻找前驱节点
    // 【核心修改】循环条件：只要没回到头，且下一个不是目标，就继续找
    while (curr->next != head && curr->next->data != target) {
        curr = curr->next;
    }

    // 如果找到了目标节点
    if (curr->next != head) {
        Node* temp = curr->next;
        curr->next = curr->next->next; // 跳过目标节点
        delete temp;
        return true;
    }

    return false; 
}

// --- 8. 反转链表 (Reverse) ---
// 逻辑基本不变，但要注意最后要把尾节点的 next 重新连回 head
void reverseList(CircularLinkedList head) {
    if (head == nullptr) return;
    if (head->next == head) return; // 空表不用反转

    Node* prev = head;       // 这里的 prev 初始化为 head，方便最后连接
    Node* curr = head->next; 
    Node* nextTemp = nullptr;

    // 注意：这里我们实际上是把 head 当作反转后的“新尾节点”的前驱来处理
    // 或者更简单的理解：把 head->next 这一串摘下来反转，最后再把尾巴连回 head
    
    // 为了逻辑清晰，我们采用标准反转，最后修正头尾关系
    prev = nullptr; 
    Node* tail = head->next; // 记录原来的第一个节点，它反转后会变成最后一个节点
    
    while (curr != head) {
        nextTemp = curr->next;
        curr->next = prev;
        prev = curr;
        curr = nextTemp;
    }
    
    // 此时：
    // prev 指向原来的最后一个节点（现在是新的第一个有效节点）
    // tail 指向原来的第一个节点（现在是新的最后一个有效节点）
    
    head->next = prev;   // 头结点指向新的第一个节点
    tail->next = head;   // 【核心修改】新的最后一个节点必须指回头结点
}

// --- 9. 释放链表内存 (Clear) ---
void clearList(CircularLinkedList& head) {
    if (head == nullptr) return;
    
    Node* curr = head->next; // 从第一个有效节点开始
    while (curr != head) {   // 遇到头结点就停止
        Node* temp = curr;
        curr = curr->next;
        delete temp;
    }
    
    delete head; // 最后删除头结点
    head = nullptr;
}

/**
 * 使用带头结点的循环链表解决约瑟夫环问题
 * @param n 总人数
 * @param k 从第k个人开始报数
 * @param m 报数到m的人出列
 */
void solveJosephus(int n, int k, int m) {
    if (n <= 0 || k <= 0 || m <= 0 || k > n) {
        cout << "Invalid input parameters." << endl;
        return;
    }

    // 1. 初始化并构建包含 n 个人的循环链表
    CircularLinkedList list = initList();
    for (int i = 1; i <= n; ++i) {
        insertAtTail(list, i);
    }
    
    cout << "初始状态: ";
    traverse(list);

    // 2. 找到报数起点 (第 k 个人)
    Node* current = search(list, k);
    if (!current) {
        cout << "Error finding start node." << endl;
        clearList(list);
        return;
    }

    cout << "从编号 " << k << " 开始报数, 每次数到 " << m << " 出列." << endl;
    cout << "出列顺序: ";

    // 3. 循环报数并删除节点
    // 当链表中不止一个有效节点时循环
    while (list->next != list) { 
        // 从 current 开始，找到第 m 个节点
        // 我们需要找到待删除节点的值
        int target_val = current->data;
        for (int i = 1; i < m; ++i) {
            current = current->next;
            // 如果 current 走到头结点，就绕回到第一个有效节点
            if (current == list) {
                current = list->next;
            }
            target_val = current->data;
        }

        // 打印并删除找到的节点
        cout << target_val << " ";
        deleteNode(list, target_val);

        // 确定下一轮报数的起点
        // 如果被删除的节点是最后一个节点，下一轮起点是链表的第一个节点
        // 否则，起点是被删除节点的下一个节点
        if (list->next == list) { // 链表已空，跳出循环
             break;
        }
        
        // 寻找下一轮的起点：即被删除节点的下一个节点
        // 我们先找到被删除节点的前一个节点
        Node* temp = list;
        while (temp->next != list && temp->next->data != target_val) {
             temp = temp->next;
        }
        
        // 如果找到了前驱节点（说明target_val确实存在），则下一轮起点是其next
        // 否则，说明删除的是最后一个节点，起点重置为第一个节点
        if (temp->next != list) {
             current = temp->next;
        } else {
             current = list->next;
        }
    }
    cout << endl;
    
    // 4. 清理内存
    clearList(list);
}

// ================= 主函数测试 =================
int main() {
    // 示例：5个人，从第1个开始，数到2出列
    // 预期出列顺序: 2 -> 4 -> 1 -> 5 -> 3
    solveJosephus(5, 1, 2);

    cout << "\n--- 另一个测试 ---" << endl;
    // 示例：7个人，从第2个开始，数到3出列
    solveJosephus(7, 2, 3);

    return 0;
}
