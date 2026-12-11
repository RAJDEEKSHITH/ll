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

// bruteForce
ListNode* removeNthNodeFromEnd(ListNode* head,int n) {
    int cnt = 0;
    ListNode* temp = head;
    while(temp != nullptr) {
        cnt++;
        temp = temp->next;
    }
    if(cnt == n) {
        ListNode* deleteNode = head;
        head = head->next;
        delete deleteNode;
        return head;
    }
    int pos = n - cnt;
    temp = head;
    while(temp != nullptr) {
        pos--;
        if(pos == 0) {
            break;
        }
        temp = temp->next;
    }
     ListNode* deleteNode = temp->next;
     temp->next = temp->next->next;
     delete deleteNode;
     return head;

}

ListNode* removeNthNodeFromEndOpt(ListNode* head,int n) {
    ListNode* fast = head;
    for(int i = 0; i < n; i++) fast = fast->next;
    if(fast == nullptr) {
        ListNode* deleteNode = head;
        head = head->next;
        delete deleteNode;
        return head; 
    }
    ListNode* slow = head;
    while(fast->next != nullptr) {
        slow = slow->next;
        fast = fast->next;
    }
    ListNode* deleteNode = slow->next;
    slow->next = slow->next->next;
    delete deleteNode;
    return head;   
}

int main()
{

    vector<int> nums1 = {1,2,3,4,5,6,7};
    ListNode *head = convertArr2LL(nums1);
    printLL(head);
    head = removeNthNodeFromEndOpt(head,4);
    printLL(head);
    return 0;
}