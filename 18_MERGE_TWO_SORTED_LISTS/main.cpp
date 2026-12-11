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
ListNode* mergeLists(ListNode* list1, ListNode* list2) {
    ListNode dummyHead(-1);
    ListNode* temp = &dummyHead;

    while (list1 && list2) {
        if (list1->val <= list2->val) {
            temp->next = list1;
            list1 = list1->next;
        } else {
            temp->next = list2;
            list2 = list2->next;
        }
        temp = temp->next;
    }
    temp->next = list1 ? list1 : list2;
    return dummyHead.next;
}

int main()
{

    vector<int> nums1 = {1,2,7,8,9};
    vector<int> nums2 = {2,3,3,4,5,10,11,13};
    ListNode* list1 = convertArr2LL(nums1);
    ListNode* list2 = convertArr2LL(nums2);
    ListNode* head = mergeLists(list1,list2);
    printLL(head);
    return 0;
}