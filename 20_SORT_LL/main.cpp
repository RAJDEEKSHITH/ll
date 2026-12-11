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

ListNode* findMiddle(ListNode* head) {
    ListNode* slow = head;
    ListNode* fast = head->next;

    while(fast != nullptr && fast->next != nullptr) {
        fast = fast->next->next;
        slow = slow->next;
    }
    return slow;
}

ListNode* sortList(ListNode* head) {
    if(head == nullptr || head->next == nullptr) return head;
    ListNode* middle = findMiddle(head);
    ListNode* leftHead = head;
    ListNode* rightHead = middle->next;
    middle->next = nullptr;
    leftHead = sortList(leftHead);
    rightHead = sortList(rightHead);
    return mergeLists(leftHead,rightHead);
}

int main()
{

    vector<int> nums1 = {7,1,3,5,2,6,8,9,4};
    ListNode* list1 = convertArr2LL(nums1);
    ListNode* head = sortList(list1);
    printLL(head);
    return 0;
}