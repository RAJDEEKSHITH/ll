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

bool ispalindrome(ListNode* head) {
    if(head == nullptr || head->next == nullptr) {
    return true;
    }
    ListNode* slow = head;
    ListNode* fast = head;
     while(fast->next != nullptr && fast->next->next != nullptr) {
        slow = slow->next;
        fast = fast->next->next;
     }
     ListNode* newHead = reverseLL(slow->next);
     ListNode* first = head;
     ListNode* second = newHead;
     while(second != nullptr) {
        if(first->val != second->val){
             reverseLL(newHead);
             return false;
        };
        first = first->next;
        second = second->next;
     }
     reverseLL(newHead);
     return true;
}

int main()
{

    vector<int> nums1 = {1, 2, 3, 2, 1,};
    ListNode *head1 = convertArr2LL(nums1);
    printLL(head1);
    cout<<ispalindrome(head1)<<endl;
    printLL(head1);
    return 0;
}