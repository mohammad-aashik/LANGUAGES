
/*
    C++ STL - VECTOR

    Vector is a dynamic array in C++ STL.

    Main Features:
    1. Stores elements of the same data type.
    2. Size can grow or shrink dynamically.
    3. Supports random access using an index.
    4. Elements are stored in contiguous memory.
    5. Provides built-in functions to manage elements.

    Header file: <vector>
*/

#include <iostream>
#include <vector>  // Required for vector
using namespace std;

int main() {

    // Create an empty vector of integers
    vector<int> numbers;

    // push_back() adds an element at the end of the vector
    numbers.push_back(10);  // Vector: {10}
    numbers.push_back(20);  // Vector: {10, 20}
    numbers.push_back(30);  // Vector: {10, 20, 30}

    // Access elements using their index
    // Vector indexing starts from 0

    cout << numbers[0] << endl;  // First element: 10
    cout << numbers[1] << endl;  // Second element: 20
    cout << numbers[2] << endl;  // Third element: 30

    // at() accesses an element and checks whether the index is valid
    cout << numbers.at(1) << endl;  // Output: 20

    // size() returns the number of elements
    cout << "Size: " << numbers.size() << endl;
    // Output: 3

    // front() returns the first element
    cout << "First: " << numbers.front() << endl;
    // Output: 10

    // back() returns the last element
    cout << "Last: " << numbers.back() << endl;
    // Output: 30

    // pop_back() removes the last element
    numbers.pop_back();
    // Vector is now: {10, 20}

    cout << "After pop_back: " << numbers.size() << endl;
    // Output: 2

    // empty() checks whether the vector contains any elements
    cout << "Is empty? " << numbers.empty() << endl;
    // Output: 0 (false), because the vector is not empty

    // Display all elements using a for loop
    cout << "Vector elements: ";

    for (int i = 0; i < numbers.size(); i++) {
        cout << numbers[i] << " ";
    }
    // Output: 10 20

    cout << endl;

    // Display elements using a range-based for loop
    cout << "Using range-based loop: ";

    for (int n : numbers) {
        cout << n << " ";
    }
    // Output: 10 20

    cout << endl;

    // insert() inserts an element at a specified position
    // begin() points to the first element
    numbers.insert(numbers.begin() + 1, 15);
    // Vector is now: {10, 15, 20}

    // erase() removes an element at a specified position
    numbers.erase(numbers.begin() + 1);
    // Vector is now: {10, 20}

    // clear() removes all elements
    // numbers.clear();
    // Vector becomes empty

    // capacity() returns the current allocated storage capacity
    cout << "Capacity: " << numbers.capacity() << endl;
    // Capacity is at least the current size; exact value can vary.

    return 0;
}
/*

### Important Vector Functions

| Function       | Explanation                                                |
| -------------- | ---------------------------------------------------------- |
| `push_back(x)` | Adds an element at the end                                 |
| `pop_back()`   | Removes the last element                                   |
| `size()`       | Returns the number of elements                             |
| `capacity()`   | Returns the allocated storage capacity                     |
| `empty()`      | Returns `true` if the vector is empty                      |
| `front()`      | Returns the first element                                  |
| `back()`       | Returns the last element                                   |
| `at(i)`        | Accesses an element with bounds checking                   |
| `insert()`     | Inserts an element at a specified position                 |
| `erase()`      | Removes an element or a range of elements                  |
| `clear()`      | Removes all elements                                       |
| `begin()`      | Returns an iterator to the first element                   |
| `end()`        | Returns an iterator to the position after the last element |

### Vector vs Normal Array

| Feature       | Normal Array                     | Vector             |
| ------------- | -------------------------------- | ------------------ |
| Size          | Fixed after creation             | Can grow or shrink |
| Index access  | Yes                              | Yes                |
| `push_back()` | No                               | Yes                |
| `size()`      | No member function               | Yes                |
| Memory        | Contiguous                       | Contiguous         |
| Header file   | Not required for built-in arrays | `<vector>`         |

### Exam Notes

1. **Vector:** A sequence container that works like a dynamic array.
2. **Dynamic size:** Elements can be added or removed during program execution.
3. **Random access:** Elements can be accessed using an index, such as `numbers[0]`.
4. **Contiguous memory:** Vector elements are stored next to one another in memory.
5. **Indexing:** Vector indices start from `0`.
6. **Bounds checking:** `at()` checks the index and throws `std::out_of_range` if it is invalid.
7. **Size vs Capacity:** `size()` counts existing elements; `capacity()` indicates how many elements can fit in the currently allocated storage without requiring reallocation.

```

### ⭐ மூன்று விஷயங்களை மறக்காதே!

- `size()` → எத்தனை elements இருக்கின்றன?
- `capacity()` → தற்போது ஒதுக்கப்பட்ட memory-ல் எத்தனை elements வரை வைத்திருக்க முடியும்?
- `empty()` → Vector காலியாக இருந்தால் `1` (`true`), இல்லையென்றால் `0` (`false`) என்று print ஆகும்.

**அடுத்ததாக `stack` படிக்கலாம்.** அது LIFO (Last In, First Out) முறையில் வேலை செய்யும்.
```
*/