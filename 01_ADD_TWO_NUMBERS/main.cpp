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

ListNode *AddTwoNumbers(ListNode *head1, ListNode *head2)
{
    int carry = 0;
    ListNode *dummyHead = new ListNode(0);
    ListNode *tail = dummyHead;
    while (head1 != nullptr && head2 != nullptr)
    {
        int sum = head1->val + head2->val + carry;
        carry = sum / 10;
        int digit = sum % 10;
        ListNode *newNode = new ListNode(digit);
        tail->next = newNode;
        tail = newNode;
        head1 = head1->next;
        head2 = head2->next;
    }
    while (head1 != nullptr)
    {
        int sum = head1->val + carry;
        carry = sum / 10;
        int digit = sum % 10;
        ListNode *newNode = new ListNode(digit);
        tail->next = newNode;
        tail = newNode;
        head1 = head1->next;
    }
    while (head2 != nullptr)
    {
        int sum = head2->val + carry;
        carry = sum / 10;
        int digit = sum % 10;
        ListNode *newNode = new ListNode(digit);
        tail->next = newNode;
        tail = newNode;
        head2 = head2->next;
    }
    if (carry)
    {
        ListNode *newNode = new ListNode(carry);
        tail->next = newNode;
        tail = newNode;
    }
    ListNode* head = dummyHead->next;
    delete dummyHead;
    return head;
}

// Optimal solution
ListNode *AddTwoNumbersOpt(ListNode *head1, ListNode *head2) {
    int carry = 0;
    ListNode *dummyHead = new ListNode(0);
    ListNode *tail = dummyHead;
    while (head1 || head2 || carry) {
        int a = head1 ? head1->val : 0;
        int b = head2 ? head2->val : 0;
        int sum = a + b + carry;
        carry = sum / 10;
        int digit = sum % 10;
        ListNode *newNode = new ListNode(digit);
        tail->next = newNode;
        tail = newNode;
        head1 = head1 ? head1->next : nullptr;
        head2 = head2 ? head2->next : nullptr;
    }
    ListNode *head = dummyHead->next;
    delete dummyHead;
    return head;
    return head;
}

int main()
{

    vector<int> nums1 = {2, 7, 9};
    vector<int> nums2 = {9, 9, 8, 7, 9, 9, 9};
    ListNode *head1 = convertArr2LL(nums1);
    ListNode *head2 = convertArr2LL(nums2);
    printLL(head1);
    printLL(head2);
    ListNode *head = AddTwoNumbersOpt(head1, head2);
    printLL(head);
    return 0;
}