#include <iostream>
using namespace std;

class Stack {
public:
    int top;
    int *data;
    int capacity;

    Stack(int n) {
        capacity = n;
        data = new int[capacity];
        top = 0;
    }

    void push(int num) {
        if (top >= capacity) {
            cout << "Stack is full" << endl;
        }
        else {
            data[top] = num;
            top++;
        }
    }

    int pop() {
        if (top == 0) {
            cout << "Stack is Empty" << endl;
            return -1;
        }
        else {
            top--;
            return data[top];
        }
    }

    void traverse() {
        if (top == 0) {
            cout << "Stack is Empty" << endl;
        }
        else {
            for (int i = 0; i < top; i++) {
                cout << data[i] << " ";
            }
            cout << endl;
        }
    }

    ~Stack() {
        delete[] data;
    }
};

int main() {
    int n;
    cin >> n;

    Stack s(n);

    s.push(10);
    s.push(50);
    s.push(70);

    s.traverse();

    cout << "Popped: " << s.pop() << endl;

    s.traverse();

    return 0;
}