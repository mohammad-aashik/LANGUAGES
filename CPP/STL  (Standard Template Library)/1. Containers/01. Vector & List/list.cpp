
/*
    C++ STL - LIST

    List is a sequence container in C++ STL.
    It is usually implemented as a Doubly Linked List.

    Features:
    1. Dynamic size
    2. Insert elements at the front and back
    3. Remove elements from the front and back
    4. No direct random access using an index
    5. Efficient insertion and deletion when the position is known
*/

#include <iostream>
#include <list>  // Required for the list container
using namespace std;

int main() {

    // Create a list of integers and initialize it with values
    list<int> numbers = {10, 20, 30};

    // push_front() adds an element at the beginning
    numbers.push_front(5);
    // List: 5 10 20 30

    // push_back() adds an element at the end
    numbers.push_back(40);
    // List: 5 10 20 30 40

    // front() returns the first element
    cout << "First element: " << numbers.front() << endl;
    // Output: 5

    // back() returns the last element
    cout << "Last element: " << numbers.back() << endl;
    // Output: 40

    // pop_front() removes the first element
    numbers.pop_front();
    // List: 10 20 30 40

    // pop_back() removes the last element
    numbers.pop_back();
    // List: 10 20 30

    // size() returns the number of elements
    cout << "Size: " << numbers.size() << endl;
    // Output: 3

    // empty() checks whether the list is empty
    cout << "Is empty? " << numbers.empty() << endl;
    // Output: 0 (false), because the list contains elements

    // Display all elements using a range-based for loop
    cout << "List elements: ";

    for (int n : numbers) {
        cout << n << " ";
    }
    // Output: 10 20 30

    cout << endl;

    // IMPORTANT:
    // list does not support direct random access using an index.
    // numbers[0] is invalid for std::list.
    // Use iterators to access elements at specific positions.

    // begin() returns an iterator to the first element
    cout << "First element using iterator: "
         << *numbers.begin() << endl;
    // Output: 10

    // remove(value) removes all elements equal to that value
    numbers.remove(20);
    // List: 10 30

    cout << "After removing 20: ";

    for (int n : numbers) {
        cout << n << " ";
    }
    // Output: 10 30

    cout << endl;

    // clear() removes all elements from the list
    numbers.clear();

    // Check whether the list is now empty
    cout << "Is empty after clear? "
         << numbers.empty() << endl;
    // Output: 1 (true), because the list is empty

    return 0;
}
/*

### Expected Output

```text
First element: 5
Last element: 40
Size: 3
Is empty? 0
List elements: 10 20 30
First element using iterator: 10
After removing 20: 10 30
Is empty after clear? 1
```

---

## Important List Functions

| Function        | Explanation                                                |
| --------------- | ---------------------------------------------------------- |
| `push_front(x)` | Adds an element at the beginning                           |
| `push_back(x)`  | Adds an element at the end                                 |
| `pop_front()`   | Removes the first element                                  |
| `pop_back()`    | Removes the last element                                   |
| `front()`       | Returns the first element                                  |
| `back()`        | Returns the last element                                   |
| `size()`        | Returns the number of elements                             |
| `empty()`       | Returns `true` if the list is empty                        |
| `remove(x)`     | Removes all elements equal to `x`                          |
| `clear()`       | Removes all elements                                       |
| `begin()`       | Returns an iterator to the first element                   |
| `end()`         | Returns an iterator to the position after the last element |

## Vector vs List

| Feature                                       | Vector                        | List                                                       |
| --------------------------------------------- | ----------------------------- | ---------------------------------------------------------- |
| Data structure                                | Dynamic array                 | Doubly linked list                                         |
| Direct index access                           | Yes: `v[0]`                   | No: `l[0]` is invalid                                      |
| `push_back()`                                 | Yes                           | Yes                                                        |
| `push_front()`                                | No                            | Yes                                                        |
| `pop_back()`                                  | Yes                           | Yes                                                        |
| `pop_front()`                                 | No                            | Yes                                                        |
| Random access                                 | O(1)                          | O(n)                                                       |
| Insertion/deletion at a known middle position | May require shifting elements | Generally O(1), excluding the cost of finding the position |

### Exam Notes

1. **List:** A sequence container, usually implemented as a doubly linked list.
2. **Dynamic size:** A list can grow or shrink as elements are added or removed.
3. **No random access:** Elements cannot be accessed directly using an index.
4. **Iterators:** Iterators can be used to traverse and access elements.
5. **Efficient insertion/deletion:** Inserting or deleting at a known position is generally efficient.
6. **Memory:** Each node requires additional memory for links to neighboring nodes.
*/