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
Node* deleteDuplicates(Node* head) {
    Node* curr = head;
    while(curr != nullptr && curr->next != nullptr) {
        Node* nextNode = curr->next;
        while(nextNode !=  nullptr && nextNode->data == curr->data) {
            Node* duplicate = nextNode;
            nextNode = nextNode->next;
            delete duplicate;
        }
        curr->next = nextNode;
        if(nextNode != nullptr) nextNode->prev = curr;
        curr = nextNode;;
    }
    return head;
}



int main() {
    
    vector<int> arr = {1,2,3,4,5,6,7};
    Node* head = convertArr2DLL(arr);
    printLL(head);

    return 0;
}