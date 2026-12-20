#include <iostream>
using namespace std;

class Queue{
    public:
        int size;
        int front;
        int back;
        int capacity;
        int *data;

    public:
        Queue(int k){
            capacity = k;
            data = new int[capacity];
            front = 0;
            back = 0;
            size = 0;
        }

    void EnQueue(int num){
        if(size == capacity){
            cout<<"Queue is Full"<<endl;
        }
        else{
            data[back] = num;
            back = (back+1) % capacity;
            size ++;
        }
    }

    int DeQueue(){
        if(size == 0){
            cout<<"Queue is Epmty"<< endl;
            return -1;
        }
        else{
            int temp = data[front];
            front = (front + 1) % capacity;
            size --;
            return temp;
        }
    }

    void Display(){
        int index = front;
        for(int i = 0; i < size; i++){
            cout<< data[index]<< " ";
            index = (index + 1) % capacity;
        }
        cout<< endl;
    }

    int Search(int elem){
        
    }

};