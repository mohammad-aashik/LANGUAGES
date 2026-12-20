
/*
    C++ STL - QUEUE

    Queue follows the FIFO principle:
    First In, First Out.

    Main Features:
    1. Elements are added at the back.
    2. Elements are removed from the front.
    3. front() accesses the first element.
    4. back() accesses the last element.
    5. Direct index access is not supported.

    Header file: <queue>
*/

#include <iostream>
#include <queue>  // Required for queue
using namespace std;

int main() {

    // Create an empty queue of integers
    queue<int> numbers;

    // push() adds an element at the back of the queue
    numbers.push(10);  // Queue: 10
    numbers.push(20);  // Queue: 10, 20
    numbers.push(30);  // Queue: 10, 20, 30

    // front() returns the first element
    cout << "Front element: " << numbers.front() << endl;
    // Output: 10

    // back() returns the last element
    cout << "Back element: " << numbers.back() << endl;
    // Output: 30

    // size() returns the number of elements
    cout << "Size: " << numbers.size() << endl;
    // Output: 3

    // empty() checks whether the queue is empty
    cout << "Is empty? " << numbers.empty() << endl;
    // Output: 0 (false), because the queue contains elements

    // pop() removes the first element
    numbers.pop();
    // Queue now: 20, 30

    cout << "Front after pop: " << numbers.front() << endl;
    // Output: 20

    cout << "Size after pop: " << numbers.size() << endl;
    // Output: 2

    return 0;
}

/*
### Expected Output

```text
Front element: 10
Back element: 30
Size: 3
Is empty? 0
Front after pop: 20
Size after pop: 2
```
*/
