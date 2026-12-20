#include <iostream>
using namespace std;

class Node{
    public:
        int num;
        Node *next;

    Node(int n){
        num = n;
        next = nullptr;
    }
};

class SinglyLinkList{
    private:
        Node *head;
        Node *tail;
        int size;

    public:
    SinglyLinkList(){
        head = nullptr;
        tail = nullptr;
        size = 0;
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
        size ++;
    }

    void InsertAtLast(int num){
        Node *temp = new Node(num);

        if(head == nullptr){
            head = temp;
            tail = temp;
        }

        else{
            tail ->next = temp;
            tail = temp;
        }
    }

    void InsertAtPosition(int num , int pos){
        if(pos<0 || pos>size){
            cout<<"Invalid Position"<<endl;
        }
        else if(pos == 0){
            InsertAtFirst(num);
        }
        else if(pos == size){
            InsertAtLast(num);
        }
        else{
            Node *temp = new Node(num);
            Node *current = head;
            for(int i =0; i<pos -1; i++){
                current = current ->next;
            }

            temp ->next = current ->next;
            current ->next = temp;
            size ++;
        }
        
    }

    void DeleteAtFirst(){
        if(head == nullptr){
            cout<<" Epmpty List"<<endl;
            return;
        }
        else{
            Node *temp = head;
            if(size == 1){
                head = nullptr;
                tail = nullptr;
            }
            else{
                head = head ->next;
            }
            delete temp;
            size --;
        }
    }
    void DeleteAtLast(){
        if(head == nullptr){
            cout<<"Epmty List"<<endl;
            return;
        }
        else{
            Node *temp = tail;
            Node *current = head;
            if(size == 1){
                head = nullptr;
                tail = nullptr;
            }
            else{
                for(int i =0; i < size -2; i++){
                    current = current ->next;
                }
                current ->next = nullptr;
                tail = current;
            }
            delete temp;
            size --;
        }
    }

    void DeleteAtPosition(int pos1){
        if(pos1<0 || pos1>size){
            cout<<"Invalid Position"<<endl;
        }
        if(head == nullptr){
            cout<<"Empty List"<< endl;
            return;
        }
        else if(pos1 == 0){
            DeleteAtFirst();
        }
        else if(pos1 == size -1){
            DeleteAtLast();
        }
        else{
            Node *current = head;
            for(int i = 0; i<pos1-1; i++){
                current = current ->next;
            }
            Node *temp = current ->next;
            temp ->next = current ->next;
            delete temp;
            size --;
        }
        
    }

    void Search(int elem){
        Node *current = head;
        for(int i = 0; i < size; i++){
            if(current ->num == elem){
                cout<< i <<" ";

            }
            current = current ->next;
        }
        cout << endl;
    }
};