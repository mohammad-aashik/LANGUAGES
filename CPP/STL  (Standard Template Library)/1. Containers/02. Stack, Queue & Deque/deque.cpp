
/*
    C++ STL - DEQUE

    Deque = Double-Ended Queue.

    A deque allows elements to be added and removed
    from both the front and the back.

    Main Features:
    1. Dynamic sequence container.
    2. Insert elements at the front and back.
    3. Remove elements from the front and back.
    4. Supports random access using an index.
    5. Elements are not necessarily stored in one
       contiguous block of memory.

    Header file: <deque>
*/

#include <iostream>
#include <deque>  // Required for deque
using namespace std;

int main() {

    // Create an empty deque of integers
    deque<int> numbers;

    // push_back() adds an element at the back
    numbers.push_back(20);  // Deque: {20}
    numbers.push_back(30);  // Deque: {20, 30}

    // push_front() adds an element at the front
    numbers.push_front(10);  // Deque: {10, 20, 30}
    numbers.push_front(5);   // Deque: {5, 10, 20, 30}

    // Display elements using index
    cout << numbers[0] << endl;  // Output: 5
    cout << numbers[1] << endl;  // Output: 10
    cout << numbers[2] << endl;  // Output: 20
    cout << numbers[3] << endl;  // Output: 30

    // at() accesses an element with bounds checking
    cout << "Element at index 1: "
         << numbers.at(1) << endl;
    // Output: 10

    // front() returns the first element
    cout << "Front: " << numbers.front() << endl;
    // Output: 5

    // back() returns the last element
    cout << "Back: " << numbers.back() << endl;
    // Output: 30

    // size() returns the number of elements
    cout << "Size: " << numbers.size() << endl;
    // Output: 4

    // pop_front() removes the first element
    numbers.pop_front();
    // Deque: {10, 20, 30}

    // pop_back() removes the last element
    numbers.pop_back();
    // Deque: {10, 20}

    // Display the remaining elements
    cout << "After removing front and back: ";

    for (int n : numbers) {
        cout << n << " ";
    }
    // Output: 10 20

    cout << endl;

    // empty() checks whether the deque is empty
    cout << "Is empty? " << numbers.empty() << endl;
    // Output: 0 (false), because elements remain

    // clear() removes all elements
    numbers.clear();

    cout << "Is empty after clear? "
         << numbers.empty() << endl;
    // Output: 1 (true)

    return 0;
}
/*

### Expected Output

```text
5
10
20
30
Element at index 1: 10
Front: 5
Back: 30
Size: 4
After removing front and back: 10 20
Is empty? 0
Is empty after clear? 1
```
*/