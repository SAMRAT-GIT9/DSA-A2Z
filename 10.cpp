#include<iostream>
#include<vector>
#include<set>
#include<map>
#include<unordered_map>
#include<algorithm>
#include<climits>
#include<unordered_set>
using namespace std;

class DNode{
    public:
    int data;
    DNode* next;
    DNode* prev;

    DNode(int d){
        this->data=d;
        this->next=NULL;
        this->prev=NULL;
    }

    DNode(int d,DNode* n,DNode* p){
        this->data=d;
        this->next=n;
        this->prev=p;
    }
};

class Node{
    public:
    int data;
    Node* next;

    //constructor with only data
    Node(int d){
        this->data=d;
        this->next=NULL;
    }
    //constructor with both data and next ptr
    Node(int d,Node* ptr){
        this->data=d;
        this->next=ptr;
    }
};

void print(Node* head) {
    Node* curr = head;
    while (curr != NULL) {
        cout << curr->data;
        if (curr->next != NULL)
            cout << " -> ";
        curr = curr->next;
    }
    cout << endl;
}

Node* insertAtHead(Node* head,int d){
    Node* newHead=new Node(d);
    if(head==NULL){
        return newHead;
    }
    newHead->next=head;
    return head;
}

Node* deleteTail(Node* head){
    if(head==NULL || head->next==NULL){
        return NULL;
    }

    // //this can also be written as
    // if(head==NULL){
    //     return NULL;
    // }
    // if(head->next==NULL){
    //     delete head; //free memory
    //     return NULL;
    // }

    Node* curr=head;
    while(curr->next->next!=NULL){
        curr=curr->next;
    }

    delete curr->next;
    curr->next=NULL;
    return head;
}

int lengthOfLL(Node* head){
    int cnt=0;
    Node* curr=head;
    while(curr!=NULL){
        cnt++;
        curr=curr->next;
    }

    return cnt;
}

bool searchValueInLL(Node* head,int key){
    //here while loop itself handles the head null checking case so no need to write redundant code
    Node* curr=head;
    while(curr!=NULL){
        if(curr->data==key){
            return true;
        }
        curr=curr->next;
    }

    return false;
}

DNode* insertAtHeadOfDLL(DNode* head,int k){
    DNode* newHead=new DNode(k);
    if(head==nullptr){
        return newHead;
    }

    newHead->next=head;
    newHead->prev=NULL;
    head->prev=newHead;

    return newHead;
} 

DNode* deleteHeadOfDLL(DNode* head){
    if(head == NULL) return NULL;

    if(head->next == NULL){
        delete head;
        return NULL;
    }

    DNode* toDelete = head;
    head = head->next;
    head->prev = NULL;
    delete toDelete;

    return head;
}

DNode* reverseDLL(DNode* head){
    if(head==NULL){
        return nullptr;
    }

    if(head->next==NULL){
        return head;
    }

    DNode* curr=head;
    DNode* newHead=NULL;
    while(curr!=NULL){
        DNode* nextt=curr->next;
        curr->next=curr->prev;
        curr->prev=nextt;
        newHead=curr;
        curr=curr->prev;
    }

    return newHead; 
}

int main(){
    Node* head=new Node(1);
    Node* node2=new Node(2);
    head->next=node2;
    Node* tail=new Node(3);
    node2->next=tail;
    print(head);

    cout<<lengthOfLL(head);
}

Node* middleOfLL(Node* head){
    if(head==NULL) return NULL;
    if(head->next==NULL) return head;

    Node* slow=head;
    Node* fast=head;
    while(fast!=NULL && fast->next!=nullptr){
        slow=slow->next;
        fast=fast->next->next;
    }

    return slow;
}

Node*  revereseLL(Node* head){
    if(head==NULL) return NULL;
    if(head->next==NULL) return head;

    Node* curr=head;
    Node* prevNode=NULL;
    Node* nextNode=NULL;
    while(curr!=NULL){
        nextNode=curr->next;
        curr->next=prevNode;
        prevNode=curr;
        curr=nextNode;
    }

    return prevNode;
}

Node* reverseLLRecursive(Node* head){
    if(head==NULL || head->next==NULL){
        return head;
    }

    Node* newHead=reverseLLRecursive(head->next);

    Node* front=newHead->next;
    front->next=head;
    head->next=NULL;

    return newHead;
}

bool detectCycleInLL(Node* head){
    if(head==NULL || head->next==NULL){
        return false;
    }

    Node* slow=head;
    Node* fast=head;
    while(fast!=NULL && fast->next!=NULL){
        slow=slow->next;
        fast=fast->next->next;
        if(slow==fast){
            return true;
        }
    }

    return false;
}

Node* startOfLoopInLL(Node* head){
    if(head==NULL || head->next==NULL){
        return head;
    }

    Node* slow=head;
    Node* fast=head;
    bool loopFound=false;
    while(fast!=NULL && fast->next!=NULL){
        slow=slow->next;
        fast=fast->next->next;

        if(slow==fast){
            loopFound=1;
            break;
        }
    }

    if(loopFound){
        Node* start=head;
        while(start!=slow){
            start=start->next;
            slow=slow->next;
        }
        return start;
    }

    return NULL;
}

int lengthOfLoopInLL(Node* head){
    Node* startpt=startOfLoopInLL(head);
    
    if(startpt==NULL) return 0;

    Node* curr=startpt;
    int cnt=1;

    while(curr!=startpt){
        curr=curr->next;
        cnt++;
    }
    return cnt;
}

bool isPalindrome(Node* head){
    if(head==NULL || head->next==NULL){
        return head;
    }

    Node* slow=head;
    Node* fast=head->next;
    while(fast!=NULL && fast->next!=NULL){
        slow=slow->next;
        fast=fast->next->next;
    }

    Node* newSecondHead=revereseLL(slow->next);
    Node* first=head;
    Node* second=newSecondHead;
    while(second!=NULL){
        if(first->data!=second->data){
            revereseLL(newSecondHead);
            return false;
        }
        first=first->next;
        second=second->next;
    }

    revereseLL(newSecondHead);
    return true;
}

Node* segregateNodes(Node* head){
    if(head == NULL || head->next == NULL) return head;

    Node* oddHead = NULL,  * oddptr = NULL;
    Node* evenHead = NULL, * evenptr = NULL;
    Node* curr = head;

    while(curr != NULL){
        int val = curr->data;
        if(val % 2 != 0){
            if(oddHead == NULL){
                oddHead = curr;        // ✅ set head
                oddptr = curr;
            } else {
                oddptr->next = curr;   // ✅ link to tail
                oddptr = curr;         // ✅ advance tail
            }
        } else {
            if(evenHead == NULL){
                evenHead = curr;       // ✅ set head
                evenptr = curr;
            } else {
                evenptr->next = curr;  // ✅ link to tail
                evenptr = curr;        // ✅ advance tail
            }
        }
        curr = curr->next;
    }

    if(evenHead == NULL) return oddHead;
    if(oddHead == NULL) return evenHead;

    evenptr->next = oddHead;  // ✅ connect lists
    oddptr->next = NULL;      // ✅ terminate

    return evenHead;
}

Node* deleteNthNodeFromEnd(Node* head, int n){
    if(head == NULL) return NULL;

    Node* fast = head;
    for(int i = 0; i < n; i++){
        if(fast == NULL) return head;  // ✅ n > length guard
        fast = fast->next;
    }

    // ✅ fast == NULL means delete head
    if(fast == NULL){
        Node* newHead = head->next;
        delete head;
        return newHead;
    }

    Node* slow = head;
    while(fast->next != NULL){         // ✅ safe — fast not NULL here
        slow = slow->next;
        fast = fast->next;
    }

    Node* toDelete = slow->next;
    slow->next = slow->next->next;
    delete toDelete;

    return head;
}

Node* deleteMiddleNodeInLL(Node* head){
    if(head == NULL || head->next == NULL){
        return NULL;
    }

    Node* slow = head;
    Node* fast = head;                               

    while(fast->next != NULL && fast->next->next != NULL){ 
        slow = slow->next;                           // ✅ stops one before middle
        fast = fast->next->next;
    }

    Node* nodeToDelete = slow->next;
    slow->next = slow->next->next;
    delete nodeToDelete;

    return head;
}

Node* sortLLWith012(Node* head){
    if(head == NULL || head->next == NULL) return head;

    Node* zeroHead = NULL, * zeroptr = NULL;
    Node* oneHead  = NULL, * oneptr  = NULL;
    Node* twoHead  = NULL, * twoptr  = NULL;

    Node* curr = head;
    while(curr != NULL){
        int val = curr->data;
        if(val == 0){
            if(zeroHead == NULL){ zeroHead = zeroptr = curr; }
            else { zeroptr->next = curr; zeroptr = curr; }
        } else if(val == 1){
            if(oneHead == NULL){ oneHead = oneptr = curr; }
            else { oneptr->next = curr; oneptr = curr; }
        } else {
            if(twoHead == NULL){ twoHead = twoptr = curr; }
            else { twoptr->next = curr; twoptr = curr; }
        }
        curr = curr->next;
    }

    if(zeroptr) zeroptr->next = NULL;
    if(oneptr)  oneptr->next  = NULL;
    if(twoptr)  twoptr->next  = NULL;

    if(zeroHead == NULL && oneHead == NULL) return twoHead;

    if(zeroHead == NULL){
        if(oneptr) oneptr->next = twoHead;  // ✅ simple if
        return oneHead;
    }

    if(oneHead == NULL){
        zeroptr->next = twoHead;
        return zeroHead;
    }

    zeroptr->next = oneHead;
    oneptr->next  = twoHead;
    return zeroHead;
}

Node* interSectionPresent(Node* head1, Node* head2) {
    if (head1 == NULL || head2 == NULL) return NULL;

    Node* temp1 = head1;
    Node* temp2 = head2;

    while (temp1 != temp2) {           // equal means intersection (or both NULL = no intersection)
        temp1 = temp1->next;
        temp2 = temp2->next;

        if (temp1 == temp2) return temp1;  // handles NULL==NULL (no intersection) too

        if (temp1 == NULL) temp1 = head2;
        if (temp2 == NULL) temp2 = head1;
    }
    return temp1;
}

Node* addOne(Node* head){
    // Reverse the list so we can add from least significant digit
    head = revereseLL(head);
    
    Node* curr = head;
    int carry = 1;  // start carry as 1 since we're adding one

    while(curr != NULL && carry != 0){
        int sum = curr->data + carry;
        curr->data = sum % 10;   // store the digit
        carry = sum / 10;        // propagate carry

        // if we're at the last node and still have carry, append a new node
        if(!curr->next && carry == 1){
            Node* newNode = new Node(1);
            curr->next = newNode;  
            carry = 0;
        }

        curr = curr->next;
    }

    // Reverse back to restore original order
    head = revereseLL(head);
    return head;
}

Node* addTwoNums(Node* head1, Node* head2){
    Node* dummy = new Node(0);  // placeholder head
    Node* curr = dummy;         // curr traverses, dummy stays fixed
    Node* temp1 = head1;
    Node* temp2 = head2;
    int carry = 0;

    while(temp1 != NULL || temp2 != NULL || carry){
        int sum = 0;

        if(temp1 != NULL){
            sum += temp1->data;
            temp1 = temp1->next;
        }

        if(temp2 != NULL){
            sum += temp2->data;
            temp2 = temp2->next;
        }

        sum += carry;
        carry = sum / 10;

        curr->next = new Node(sum % 10);  // append to chain
        curr = curr->next;                // advance curr, dummy stays at head
    }

    return dummy->next;  // dummy->next is the actual first node
}

DNode* DeleteAllKey(DNode* head, int k){
    DNode* temp = head;

    while(temp != NULL){
        if(temp->data == k){
            DNode* nextNode = temp->next;
            DNode* prevNode = temp->prev;

            if(temp == head){
                head = nextNode;          // move head forward
                if(head != NULL)          // list not empty after deletion
                    head->prev = NULL;
            } else {
                prevNode->next = nextNode;            // bypass temp
                if(nextNode != NULL)                  // temp wasn't last node
                    nextNode->prev = prevNode;
            }

            delete temp;
            temp = nextNode;   // use saved pointer, not temp->next (temp is deleted)
        } else {
            temp = temp->next;
        }
    }
    return head;
}

DNode* findTail(DNode* head){
    if(head==NULL || head->next==NULL){
        return head;
    }
    DNode* curr=head;
    while(curr->next!=NULL){
        curr=curr->next;
    }
    return curr;
}

vector<pair<int,int>> PairWithGivenSumInSortedDLL(DNode* head, int k){
    vector<pair<int,int>> ans;
    DNode* tail = findTail(head);
    DNode* curr = head;

    while(curr != tail && curr->prev != tail){  // pointers haven't met or crossed
        int sum = curr->data + tail->data;
        if(sum == k){
            ans.push_back({curr->data, tail->data});
            curr = curr->next;
            tail = tail->prev;
        }else if(sum < k){
            curr = curr->next;
        }else{
            tail = tail->prev;
        }
    }

    return ans;
}

DNode* removeDuplicatesFromSortedDLL(DNode* head){

    if(head==NULL || head->next==NULL){
        return head;
    }

    DNode* temp=head;
    while(temp!=NULL && temp->next!=NULL){
        DNode* nextNode=temp->next;
        while(nextNode!=NULL && nextNode->data==temp->data){
            DNode* toDelete=nextNode;
            nextNode=nextNode->next;
            delete toDelete;
        }

        temp->next=nextNode;
        if(nextNode!=NULL){
            nextNode->prev=temp;
        }
        temp=temp->next;
    }

    return head;
}

Node* getKthNode(Node* temp, int k){
    k = k-1;  // already at 1st node, so move only k-1 times
    while(temp != NULL && k > 0){
        k--;
        temp = temp->next;
    }
    return temp;  // returns kth node, or NULL if list has fewer than k nodes
}

Node* reverseInKGroups(Node* head, int k){
    Node* temp = head;
    Node* prevLast = NULL;  // tracks the last node of the previous reversed group

    while(temp != NULL){
        // find the kth node of the current group
        Node* kthNode = getKthNode(temp, k);

        // if fewer than k nodes remain, no reversal needed
        if(kthNode == NULL){
            if(prevLast){
                prevLast->next = temp;  // connect previous group to remaining nodes
            }   
            break;
        }

        Node* nextNode = kthNode->next;  // save start of next group
        kthNode->next = NULL;            // cut the group off to reverse it in isolation
        revereseLL(temp);                 // reverse current group (temp is now the tail)

        // connect reversed group to the rest of the list
        if(temp == head){
            head = kthNode;              // kthNode is new head after reversal
        }else{
            prevLast->next = kthNode;    // connect previous group to new front of current group
        }

        prevLast = temp;   // temp is now the tail of the reversed group
        temp = nextNode;   // move to the start of the next group
    }

    return head;
}  

Node* getNthNode(Node* temp, int i){
    i = i-1;
    while(temp != NULL && i > 0){
        temp = temp->next;
        i--;
    }
    return temp;
}

Node* rotateLL(Node* head, int k){
    if(head == NULL || head->next == NULL) return head;

    Node* tail = head;
    int len = 1;                    // start at 1 since we're already at head
    while(tail->next != NULL){
        len++;
        tail = tail->next;
    }

    if(k % len == 0) return head;

    k = k % len;
    tail->next = head;              // make circular

    Node* newLastNode = getNthNode(head, len-k);
    head = newLastNode->next;       // new head is (len-k+1)th node
    newLastNode->next = NULL;       // break the circle

    return head;
}

