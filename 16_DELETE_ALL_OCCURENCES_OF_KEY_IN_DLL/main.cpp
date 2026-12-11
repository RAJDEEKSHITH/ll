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

Node* deleteDuplicatesDLL(Node* head, int key) {
    Node* curr = head;

    while(curr != nullptr) {
        if(curr->data == key) {
            Node* nextNode = curr->next;
            Node* prevNode = curr->prev;
            if(prevNode) 
            prevNode->next = nextNode;
            else {
                head = nextNode;
            }
            if(nextNode) nextNode->prev = prevNode;
            delete curr;
            curr = nextNode;
        }
        else {
            curr = curr->next;
        }
    }

    return head;
}

int main() {
    
    vector<int> arr = {1,2,3,4,5,6,7};
    Node* head = convertArr2DLL(arr);
    printLL(head);

    return 0;
}