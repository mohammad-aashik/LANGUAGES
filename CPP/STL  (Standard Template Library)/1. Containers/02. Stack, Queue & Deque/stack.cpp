
/*
    C++ STL - STACK

    Stack follows the LIFO principle:
    Last In, First Out.

    Main Features:
    1. Elements are added and removed from the top.
    2. Only the top element can be accessed directly.
    3. No direct index access, such as stack[0].
    4. Useful for undo operations, function calls, and expression evaluation.

    Header file: <stack>
*/

#include <iostream>
#include <stack>  // Required for stack
using namespace std;

int main() {

    // Create an empty stack of integers
    stack<int> numbers;

    // push() adds an element to the top of the stack
    numbers.push(10);  // Stack: 10
    numbers.push(20);  // Stack: 10, 20
    numbers.push(30);  // Stack: 10, 20, 30 (top = 30)

    // top() returns the top element without removing it
    cout << "Top element: " << numbers.top() << endl;
    // Output: 30

    // size() returns the number of elements
    cout << "Size: " << numbers.size() << endl;
    // Output: 3

    // empty() checks whether the stack contains any elements
    cout << "Is empty? " << numbers.empty() << endl;
    // Output: 0 (false), because the stack is not empty

    // pop() removes the top element
    numbers.pop();
    // Stack now contains: 10, 20 (top = 20)

    cout << "After pop: " << numbers.top() << endl;
    // Output: 20

    cout << "Size after pop: " << numbers.size() << endl;
    // Output: 2

    // Remove all remaining elements
    numbers.pop();  // Removes 20
    numbers.pop();  // Removes 10

    // Check whether the stack is empty
    cout << "Is empty now? " << numbers.empty() << endl;
    // Output: 1 (true), because the stack is empty

    return 0;
}
/*

### Expected Output

```text
Top element: 30
Size: 3
Is empty? 0
After pop: 20
Size after pop: 2
Is empty now? 1
```
*/