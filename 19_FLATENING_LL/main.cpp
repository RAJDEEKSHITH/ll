#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <stack>

using namespace std;

class ListNode
{
public:
    int val;
    ListNode *next;
    ListNode() : val(0), next(nullptr) {}
    ListNode(int x) : val(x), next(nullptr) {}
    ListNode(int x, ListNode *next) : val(x), next(next) {}
};

class MultiLevelNode {
public:
    int val;
    MultiLevelNode* next;
    MultiLevelNode* child;

    MultiLevelNode() : val(0), next(nullptr), child(nullptr) {}
    MultiLevelNode(int x) : val(x), next(nullptr), child(nullptr) {}
    MultiLevelNode(int x, MultiLevelNode* next, MultiLevelNode* child)
        : val(x), next(next), child(child) {}
};

void printLL(ListNode *head)
{
    while (head != nullptr)
    {
        cout << head->val << " ";
        head = head->next;
    }
    cout << endl;
}

void printVerticalList(MultiLevelNode* head) {
    while (head != nullptr) {
        cout << head->val << " ";
        head = head->child;
    }
    cout << endl;
}

ListNode* convertArr2LL(vector<int> &nums) {
    if (nums.empty())
        return nullptr;
    ListNode *head = new ListNode(nums[0]);
    ListNode *last = head;
    for (int i = 1; i < nums.size(); i++)
    {
        ListNode *temp = new ListNode(nums[i]);
        last->next = temp;
        last = temp;
    }
    return head;
}

MultiLevelNode* convertVerticalList(vector<int> arr) {
    if(arr.empty()) return nullptr;
    MultiLevelNode* newHead = new MultiLevelNode(arr[0]);
    MultiLevelNode* temp = newHead;
    
    for(int i = 1; i < arr.size(); i++) {
        MultiLevelNode* newNode = new MultiLevelNode(arr[i]);
        temp->child = newNode;
        temp = newNode;
    }
    return newHead;
}

MultiLevelNode* createMultiLevelList() {
    // Top level
    MultiLevelNode* n1 = new MultiLevelNode(1);
    MultiLevelNode* n2 = new MultiLevelNode(4);
    MultiLevelNode* n3 = new MultiLevelNode(7);
    MultiLevelNode* n4 = new MultiLevelNode(10);
    MultiLevelNode* n5 = new MultiLevelNode(15);

    n1->next = n2;
    n2->next = n3;
    n3->next = n4;
    n4->next = n5;

    // Column 1: 1 -> 3 -> 5 -> 8
    n1->child = new MultiLevelNode(3);
    n1->child->child = new MultiLevelNode(5);
    n1->child->child->child = new MultiLevelNode(8);

    // Column 2: 4 -> 6 -> 9
    n2->child = new MultiLevelNode(6);
    n2->child->child = new MultiLevelNode(9);

    // Column 3: 7 -> 11 -> 13
    n3->child = new MultiLevelNode(11);
    n3->child->child = new MultiLevelNode(13);

    // Column 4: 10 -> 12 -> 14 -> 18
    n4->child = new MultiLevelNode(12);
    n4->child->child = new MultiLevelNode(14);
    n4->child->child->child = new MultiLevelNode(18);

    // Column 5: 15 -> 16 -> 20
    n5->child = new MultiLevelNode(16);
    n5->child->child = new MultiLevelNode(20);

    return n1;
}

// Optimal :
ListNode *reverseLL(ListNode *head)
{
    if (head == nullptr || head->next == nullptr)
        return head;
    ListNode *front = nullptr;
    ListNode *curr = head;
    ListNode *prev = nullptr;
    while (curr != nullptr)
    {
        front = curr->next;
        curr->next = prev;
        prev = curr;
        curr = front;
    }
    return prev;
}


// bruteforce
MultiLevelNode *flatteningListBrute(MultiLevelNode *head) {
    vector<int> list;
    MultiLevelNode *t1 = head;
    while (t1 != nullptr)
    {
        MultiLevelNode *t2 = t1;
        while (t2 != nullptr)
        {
            list.push_back(t2->val);
            t2 = t2->child;
        }
        t1 = t1->next;
    }
    sort(list.begin(), list.end());
    return convertVerticalList(list);
}

// optimal
MultiLevelNode* mergeMultiList(MultiLevelNode* list1, MultiLevelNode* list2) {
    MultiLevelNode* dummyNode = new MultiLevelNode(-1);
    MultiLevelNode* res = dummyNode;

    while(list1 != nullptr && list2 != nullptr) {
        if(list1->val < list2->val) {
            res->child = list1;
            res = list1;
            list1 = list1->child;
        }
        else {
            res->child = list2;
            res = list2;
            list2 = list2->child;
        }
        res->next = nullptr;
    }
    if(list1) res->child = list1;
    else res->child = list2;
    return dummyNode->child;
}

MultiLevelNode* flatteningRecurisve(MultiLevelNode* head) {
    if(head == nullptr || head->next == nullptr) return head;
    MultiLevelNode* mergedHead = flatteningRecurisve(head->next);
    return mergeMultiList(head,mergedHead);
}

// iterative 
MultiLevelNode* flatteningIterative(MultiLevelNode* head) {
    if(head == nullptr)    return nullptr;
    MultiLevelNode* curr = head->next;
    head->next = nullptr;

    while(curr != nullptr)     {
        MultiLevelNode* next = curr->next;
        curr->next = nullptr;
        head = mergeMultiList(head, curr);
        curr = next;
    }
    return head;
}

int main() {    
     MultiLevelNode* head = createMultiLevelList();
     MultiLevelNode* ans = flatteningIterative(head);
     printVerticalList(ans);
    return 0;
}