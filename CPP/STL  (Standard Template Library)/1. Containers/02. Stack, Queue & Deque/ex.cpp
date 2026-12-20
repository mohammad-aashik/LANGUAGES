#include <iostream>
using namespace std;

class Stack{
    private:
        int top;
        int *data;
        int capacity;

    public:
        Stack(int k){
            top = 0;
            capacity = k;
            data = new int[capacity];
        }

    void push(int num){
        if(top >= capacity){
            cout<<"Stack is full"<<endl;
        }
        else{
            data[top] = num;
            top ++;
        }
    }

    int pop(){
        if(top == 0){
            cout<<"Empty Stack"<<endl;
            return -1;
        }
        else{
            top --;
            return data[top];
        }
    }

    void traverse(){
        if(top == 0){
            cout<<"Stack is Epmty"<<endl;
        }
        else{
            for(int i =0; i < top; i++){
                cout<< data[i]<< " ";
            }
            cout<< endl;
        }
    }
};

int main(){
    int n;
    cin>>n;

    Stack s(n);
    
    s.push(20);
    s.push(10);
    s.push(40);


    return 0;
}