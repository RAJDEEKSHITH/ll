#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include<stack>
#include<unordered_map>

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
void printLL(ListNode *head)
{
    while (head != nullptr)
    {
        cout << head->val << " ";
        head = head->next;
    }
    cout << endl;
}

ListNode *convertArr2LL(vector<int> &nums)
{   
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

ListNode* reverseLL(ListNode* head) {
    if(head == nullptr || head->next == nullptr) return head;
    ListNode* front = nullptr;
    ListNode* curr = head;
    ListNode* prev = nullptr;
     while(curr != nullptr) {
        front = curr->next;
        curr->next = prev;
        prev = curr;
        curr = front;
     } 
     return prev;
}


// brute force using hashmap
ListNode* getIntersectioNode(ListNode* headA, ListNode* headB) {
    if(headA == nullptr || headB == nullptr) return nullptr;
    ListNode* temp = headA;
    unordered_map<ListNode*,int> mp;
    while(temp != nullptr) {
        mp[temp] = 1;
        temp = temp->next;
    }
    temp = headB;
    while(temp != nullptr) {
        if(mp.find(temp) != mp.end()) return temp;
        temp = temp->next;
    }
    return nullptr;
}

// not prefered
ListNode* getIntersectioNodeOpt(ListNode* headA, ListNode* headB) {
    if(headA == nullptr || headB == nullptr) return nullptr;
    ListNode* h1 = headA;
    ListNode* h2 = headB;
   
    while(h1 != h2){
        h1 = h1->next;  
        h2 = h2->next;
        if(h1 == h2) return h1;
        if(h1 == nullptr) {
            h1 = headB;
        }
        if(h2 == nullptr) {
            h2 = headA;
        }
    }
    return h1;
}

// prefer this version
ListNode* getIntersectioNodeOptPrefered(ListNode* headA, ListNode* headB) {
        ListNode* h1 = headA;
        ListNode* h2 = headB;
        while (h1 != h2) {
            h1 = (h1 == nullptr) ? headB : h1->next;
            h2 = (h2 == nullptr) ? headA : h2->next;
        }

        return h1;
}

int main()
{

    vector<int> nums1 = {1,2,8,9,9};
    ListNode *head1 = convertArr2LL(nums1);
    // printLL(head1);
    ListNode* common = new ListNode(8);
common->next = new ListNode(4);
common->next->next = new ListNode(5);

ListNode* headA = new ListNode(4);
headA->next = new ListNode(1);
headA->next->next = common;

ListNode* headB = new ListNode(5);
headB->next = new ListNode(6);
headB->next->next = new ListNode(1);
headB->next->next->next = common;
    // head1 = plusOne(head1);
    ListNode* head = getIntersectioNodeOpt(headA,headB);
    cout<<head->val<<endl;
    return 0;
}