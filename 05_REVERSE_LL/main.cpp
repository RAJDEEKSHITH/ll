#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include<stack>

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

// bruteforce 
ListNode* reverseLLBrute(ListNode* head) {
    ListNode* curr = head;
    stack<int> st;
    while(curr != nullptr) {
        st.push(curr->val);
        curr = curr->next;
    }
    curr = head;
    while(curr != nullptr) {
        curr->val = st.top();
        st.pop();
        curr = curr->next;
    }
    return head;
}

// Optimal : 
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


int main()
{

    vector<int> nums1 = {1, 2, 3, 4, 5, 6, 7};
    ListNode *head = convertArr2LL(nums1);
    printLL(head);
    head = reverseLLBrute(head);
    printLL(head);
    return 0;
}