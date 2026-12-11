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

// brute force : Time - O(2N) = O(N) , space - O(N)
ListNode* oddEvenListbrute(ListNode* head) {
    if(head == nullptr || head->next == nullptr) return head;
    ListNode* temp = head;
    vector<int> arr;
    while(temp!= nullptr && temp->next != nullptr) {
        arr.push_back(temp->val);
        temp = temp->next->next;
    }
    if(temp) arr.push_back(temp->val);
    temp = head->next;
    while(temp != nullptr && temp->next != nullptr) {
        arr.push_back(temp->val);
        temp = temp->next->next;
    }
    if(temp) arr.push_back(temp->val);
    temp = head;
    for(int i = 0; i < arr.size(); i++) {
        temp->val = arr[i];
        temp = temp->next;
    }       
    return head;
}



// optimal solution : Time - O(N), Space - O(1)
ListNode* oddEvenListOpt(ListNode* head) {
        if(head == nullptr || head->next == nullptr) return head;
        ListNode* odd = head;
        ListNode* even = head->next;
        ListNode* evenHead = head->next;
        while(even != nullptr && even->next != nullptr) {
            odd->next = odd->next->next;
            even->next = even->next->next;
            odd = odd->next;
            even = even->next;
        }
        odd->next = evenHead;
        return head;
}


int main()
{

    vector<int> nums1 = {1, 2, 3, 4, 5, 6, 7, 8, 9};
    ListNode *head = convertArr2LL(nums1);
    printLL(head);
    head = oddEvenListbrute(head); 
    printLL(head);
    return 0;
}