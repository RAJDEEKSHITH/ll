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

ListNode* findKthNode(ListNode* start, int k) {
    while(start != nullptr && k > 1) {
        start = start->next;
        k--;
    }
    return start;
}

ListNode* reverseKGroup(ListNode* head, int k) {
        ListNode* start = head;
        ListNode* kthNode = nullptr;
        ListNode* prevNode = nullptr;
        ListNode* nextNode = nullptr;
        while(true){
            kthNode = findKthNode(start,k);
            if(kthNode == nullptr) {
                if(prevNode != nullptr) {
                    prevNode->next = start;
                }
                break;
            }
            nextNode = kthNode->next;
            kthNode->next = nullptr;
            ListNode* newNode = reverseLL(start);
            if(prevNode == nullptr) {
                head = newNode;
            }
            else {
                prevNode->next = newNode;
            }
            prevNode = start;
            start = nextNode;
        }
        return head;
}

int main()
{

    vector<int> nums1 = {1, 2, 3, 4, 5, 6, 7,8,9};
    ListNode *head = convertArr2LL(nums1);
    printLL(head);
    ListNode* head1 = reverseKGroup(head,3);
    printLL(head1);
    return 0;
}