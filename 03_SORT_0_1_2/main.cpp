#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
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

// bruteforce : Time - O(2N) = O(2N) , Space - O(1)
ListNode* sortZOT(ListNode* head) {
    ListNode* temp = head;
    int zeros = 0,ones = 0, twos = 0;
    while(temp != nullptr) {
        if(temp->val == 0) zeros++;
        else if(temp->val == 1) ones++;
        else twos++;
        temp = temp->next;
    }
    temp = head;
    while(temp != nullptr) {
        if(zeros > 0) {
            temp->val = 0;
            zeros--;
        }
        else if(ones > 0) {
            temp->val = 1;
            ones--;
        }
        else {
            temp->val = 2;
            twos--;
        }
        temp = temp->next;
    }
    return head;
}

// Optimal 
ListNode* sortZOTOpt(ListNode* head) {
    if(head == nullptr || head->next == nullptr) return head;
    ListNode* zeroHead = new ListNode(-1);
    ListNode* oneHead = new ListNode(-1);
    ListNode* twoHead = new ListNode(-1);
    ListNode *zero = zeroHead, *one = oneHead, *two = twoHead;
    ListNode* temp = head;
    while(temp != nullptr) {
        ListNode* nextNode = temp->next;
        if(temp->val == 0) {
            zero->next = temp;
            zero = temp;
        }
        else if(temp->val == 1) {
            one->next = temp;
            one = temp;
        }
        else {
            two->next = temp;
            two = temp;
        }
        temp->next = nullptr;
        temp = nextNode;
    }
    zero->next = (oneHead->next) ? (oneHead->next) : (twoHead->next);
    one->next = twoHead->next;
    two->next = nullptr;
    head = zeroHead->next;
    if(head == nullptr) {
        head = oneHead->next;
    }
    if(head == nullptr) {
        head = twoHead->next;
    }
    delete zeroHead; delete oneHead; delete twoHead;
    return head;
}


int main()
{

    vector<int> nums1 = {1, 1, 2, 2, 1, 0, 0, 0, 2};
    ListNode *head = convertArr2LL(nums1);
    printLL(head);
    head = sortZOTOpt(head);
    printLL(head);
    return 0;
}