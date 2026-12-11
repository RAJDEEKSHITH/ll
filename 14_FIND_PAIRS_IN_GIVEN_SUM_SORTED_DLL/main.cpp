#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
using namespace std;
class Node {
public:
    int data;
    Node* next;
    Node* prev;
    Node(int data1)
        : data(data1), next(nullptr), prev(nullptr) {}

    Node(int data1, Node* prev1, Node* next1)
        : data(data1), prev(prev1), next(next1) {}
};

Node* convertArr2DLL(vector<int>& nums) {
    if(nums.empty()) return nullptr;

    Node* head = new Node(nums[0]);
    Node* tail = head;

    for(int i = 1; i < nums.size(); i++) {
        Node* current = new Node(nums[i], tail, nullptr);
        tail->next = current;
        tail = current;
    }

    return head;
}

void printLL(Node* head) {
    while(head != nullptr) {
        cout<<head->data<<" ";
        head = head->next;
    }
    cout<<endl;
}
// bruteforce
vector<vector<int>> sumPairs(Node* head, int sum) {
    vector<vector<int>> ans;
    Node* temp1 = head;
    while(temp1 != nullptr) {
        Node* temp2 = temp1->next;
        while(temp2 != nullptr && temp1->data + temp2->data <= sum) {
            if(temp1->data + temp2->data == sum) {
                ans.push_back({temp1->data, temp2->data});
            }
            temp2 = temp2->next;
        }
        temp1 = temp1->next;
    }
    return ans;
}

// optimal
vector<vector<int>> sumPairsOpt(Node* head, int sum) {
    vector<vector<int>> ans;
    if(head == nullptr) return ans;
    Node* left = head;
    Node* right = head;

    while(right->next != nullptr) {
        right = right->next;
    }
    while(left != right && left->prev != right) {
        int curSum = left->data + right->data;
        if(curSum == sum) {
            ans.push_back({left->data, right->data});
            left = left->next;
            right = right->prev;
        }
        else if(curSum < sum) {
            left = left->next;
        }
        else {
            right = right->prev;
        }
    }

    return ans;
}




int main() {
    
    vector<int> arr = {1,2,3,4,5,6,7};
    Node* head = convertArr2DLL(arr);
    printLL(head);
    for(auto row : sumPairs(head,6)) {
        for(int val : row) {
            cout<<val<<" ";
        }
        cout<<endl;
    }
    return 0;
}