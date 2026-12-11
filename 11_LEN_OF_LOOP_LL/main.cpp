#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <stack>
#include <unordered_map>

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
int lenOfLoop(ListNode *head)
{
    if (head == nullptr || head->next == nullptr)
        return 0;
    ListNode *temp = head;
    int timer = 1;
    unordered_map<ListNode *, int> mp;
    while (temp != nullptr)
    {
        if (mp.find(temp) != mp.end())
        {
            int value = mp[temp];
            return timer - value;
        }
        mp[temp] = timer;
        timer++;
        temp = temp->next;
    }
    return 0;
}

int findLength(ListNode *slow, ListNode *fast)
{
    int len = 1;
    slow = slow->next;
    while (slow != fast)
    {
        slow = slow->next;
        len++;
    }
    return len;
}

int lenOfLoopOpt(ListNode *head)
{
    if (head == nullptr || head->next == nullptr)
        return 0;
    ListNode *slow = head;
    ListNode *fast = head;

    while (fast != nullptr && fast->next != nullptr)
    {
        slow = slow->next;
        fast = fast->next->next;
        if (slow == fast)
            return findLength(slow, fast);
    }
    return 0;
}

int main()
{

    vector<int> nums1 = {1, 2, 8, 9, 9};
    ListNode *n1 = new ListNode(1);
    ListNode *n2 = new ListNode(2);
    ListNode *n3 = new ListNode(3);
    ListNode *n4 = new ListNode(4);
    ListNode *n5 = new ListNode(5);

    n1->next = n2;
    n2->next = n3;
    n3->next = n4;
    n4->next = n5;
    n5->next = n3;
    cout << lenOfLoopOpt(n1) << endl;
    return 0;
}