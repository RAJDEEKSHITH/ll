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

ListNode* plusOne(ListNode* head) {
    ListNode* curr = reverseLL(head);
    ListNode* temp = curr;
    int carry = 1;
    ListNode* prev = nullptr;
    while(curr != nullptr && carry != 0) {
        int sum = carry + curr->val;
        carry = sum / 10;
        int digit = sum % 10;
        curr->val = digit;
        prev = curr;
        curr = curr->next;
    }
    if(carry > 0) {
        ListNode* newNode = new ListNode(carry);
        prev->next = newNode;
        prev = newNode;
    }
    head = reverseLL(temp);
    return head;
}

int main()
{

    vector<int> nums1 = {1,2,8,9,9};
    ListNode *head1 = convertArr2LL(nums1);
    printLL(head1);
    head1 = plusOne(head1);
    printLL(head1);
    return 0;
}