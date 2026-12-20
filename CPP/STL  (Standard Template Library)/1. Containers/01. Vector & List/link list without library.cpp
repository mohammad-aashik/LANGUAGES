#include <iostream>
using namespace std;

class Node{
    public:
        int num;
        Node *next;

    Node(int n) { 
        num = n; 
        next = nullptr; 
    }
};

class SinglyLinkedList{

    private:
        Node* head;
        Node* tail;
        int size;
        
    public:
    SinglyLinkedList(){
        size = 0;
        head = nullptr;
        tail = nullptr;

    }

    void InsertAtFirst(int num){
        Node *temp = new Node(num);

        if(head == nullptr){
            head = temp;
            tail = temp;
        }
        else{
            temp ->next = head;
            head = temp;
        }
        size++;
    }

    void InserAtLast(int num){
        Node *temp = new Node(num);

        if(head == nullptr){
            head = temp;
            tail = temp;

        }
        else{
            tail -> next = temp;
            tail = temp;
        }
        size++;
    }

    void InsertAtPosition(int num , int pos){
        if(pos<0 || pos>size){
            cout<<"Invalid Position"<<endl;
        }
        else if(pos == 0){
            InsertAtFirst(num);
        }
        else if(pos == size){
            InserAtLast(num);
        }
        else{
            Node *temp = new Node(num);
            Node *current = head;
            for(int i=0; i<pos-1; i++){
                current = current -> next;
            }

            temp -> next = current ->next;
            current-> next = temp;
            size++;
        }
    }

    void DeleteAtFirst(){
        if(head == nullptr){
            cout<<"List is Empty"<<endl;
            return;
        }
        else{
            Node *temp = head;
            if(size==1){
                head = nullptr;
                tail = nullptr; 
            }
            else{ 
                head = head->next;
                
                
            } 
            delete temp;
            size--;
        }

    }
    void DeleteAtLast(){
        if(head == nullptr){
            cout<<"List is Empty"<<endl;
        }
        else{
            Node *temp = tail;
            if(size==1){
                head = nullptr;
                tail = nullptr; 
            }
            else{
                Node *current = head;
                for(int i=0; i<size-2; i++){
                    current = current ->next;
                }
                tail = current;
                tail ->next = nullptr;

            }
            delete temp;
            size--;
        }
    }
    void DeleteAtPosition(int pos){
        if(pos<0 || pos>=size){
            cout<<"Invalid Position"<<endl;
        }
        else if(pos == 0){
            DeleteAtFirst();
        }
        else if(pos == size -1){
            DeleteAtLast();
        }
        else{
            Node *current = head;
            for(int i =0; i<pos-1; i++){
                current = current -> next;
            }

            Node *temp = current ->next;
            current ->next = temp ->next;
            delete temp;
            size--;
        }
    }
    void search(int elem) { 

        Node* current = head;
        cout << "Positions of the nodes with element " << elem << " : ";

        for (int i = 0; i < size; i++) {

            if(current->num == elem)
                cout << i << " ";

            current = current->next;
        }
        cout << endl;
    }

};