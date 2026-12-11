#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include<stack>
#include<unordered_map>

using namespace std;


class Node {
public:
    int val;
    Node* next;
    Node* random;
    
    Node(int _val) {
        val = _val;
        next = NULL;
        random = NULL;
    }
};

void printLL(Node *head)
{
    while (head != nullptr)
    {
        cout << head->val << " ";
        head = head->next;
    }
    cout << endl;
}

Node *convertArr2LL(vector<int> &nums)
{   
    Node *head = new Node(nums[0]);
    Node *last = head;
    for (int i = 1; i < nums.size(); i++)
    {
        Node *temp = new Node(nums[i]);
        last->next = temp;
        last = temp;
    }
    return head;
}

// bruteforce - Time - O(2N) = O(N), space - O(N)
Node* copyRandomList(Node* head) {
    unordered_map<Node*,Node*> mp;
    Node* temp = head;
    while(temp != nullptr) {
        Node* newNode = new Node(temp->val);
        mp[temp] = newNode;
        temp = temp->next;
    }        
    temp = head;
    while(temp != nullptr) {
        Node* copyNode = mp[temp];
        copyNode->next = mp[temp->next];
        copyNode->random = mp[temp->random];
        temp = temp->next;
    }
    return mp[head];
}

// optimal
Node* copyRandomList(Node* head) {
    Node* temp = head;
    while(temp != nullptr) {
        Node* newNode = new Node(temp->val);
        newNode->next = temp->next;
        temp->next = newNode;
        temp = newNode->next;
    }
    temp = head;
    while(temp != nullptr) {
        temp->next->random = temp->random ? temp->random->next : nullptr;
         temp = temp->next->next;
    }
    Node dummyHead(-1);
    Node* res = &dummyHead;
    temp = head;
    while(temp != nullptr) {
        res->next = temp->next;
        res = res->next;
        temp->next = res->next;
        temp = temp->next;
    }
    return dummyHead.next;
}

int main()
{

    vector<int> nums1 = {7,1,3,5,2,6,8,9,4};
    Node* list1 = convertArr2LL(nums1);
    
    return 0;
}