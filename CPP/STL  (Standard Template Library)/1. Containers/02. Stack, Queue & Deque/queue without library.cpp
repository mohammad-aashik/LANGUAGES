#include <iostream>
using namespace std;

class Queue{
    public:
        int size;
        int capacity;
        int front;
        int back;
        int *data;

    Queue(int cap){
        capacity = cap;
        size = 0;
        data = new int[capacity];
        front = 0;
        back = 0;
    }

    //Enqueue = inseting value 
    void Enqueue(int num){
        if(size == capacity){
            cout<<"Queue is Full"<<endl;
        }
        else{
            data[back] = num;
            back = (back + 1)% capacity;
            size++;
        }
    }

    // Dequeue = delete the last value
    int Dequeue(){
        if(size == 0){
            cout<<"Queue is Empty"<<endl;
            return -1;
        }
        else{
            int temp = data[front];
            front = (front+1)%capacity;
            size--;

            return temp;
        }
    }

    void display(){
        if(size == 0){
            cout<<"Queue is Empty"<<endl;

        }
        else{
            for(int i=0; i<size; i++){
                cout<<data[(front +i) % capacity]<<" ";
            }
        }
    }

    int Search(int k) {
    if (size == 0) {
        cout << "Empty Queue" << endl;
        return -1;
    }

    if (k < 0 || k >= size) {
        cout << "Out of range" << endl;
        return -1;
    }

    int index = (front + k) % capacity;
    return data[index];
}

};

int main() {
    int cap;
    cin >> cap;

    Queue q(cap);

    q.Enqueue(10);
    q.Enqueue(20);
    q.Enqueue(30);

    q.display();
    cout << endl;

    cout << q.Search(1) << endl;

    cout << q.Dequeue() << endl;

    q.display();
    cout << endl;

    return 0;
}