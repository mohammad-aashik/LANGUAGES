
/*
    C++ STL - SET

    A set stores unique elements in sorted order.

    Main Features:
    1. Duplicate values are not allowed.
    2. Elements are automatically sorted.
    3. Direct index access is not supported.
    4. insert() adds an element.
    5. erase() removes an element.

    Header file: <set>
*/

#include <iostream>
#include <set>
using namespace std;

int main() {

    // Create an empty set of integers
    set<int> numbers;

    // Insert elements into the set
    numbers.insert(30);
    numbers.insert(10);
    numbers.insert(20);
    numbers.insert(10);  // Duplicate: will not be added
    numbers.insert(40);

    // Display elements in sorted order
    cout << "Set elements: ";

    for (int n : numbers) {
        cout << n << " ";
    }

    cout << endl;
    // Output: Set elements: 10 20 30 40

    // size() returns the number of unique elements
    cout << "Size: " << numbers.size() << endl;
    // Output: Size: 4

    // count() checks whether a value exists
    cout << "Count of 20: " << numbers.count(20) << endl;
    // Output: 1 (value exists)

    cout << "Count of 50: " << numbers.count(50) << endl;
    // Output: 0 (value does not exist)

    // find() searches for an element
    if (numbers.find(30) != numbers.end()) {
        cout << "30 exists in the set" << endl;
    } else {
        cout << "30 does not exist" << endl;
    }

    // erase() removes the specified value
    numbers.erase(20);

    cout << "After erasing 20: ";

    for (int n : numbers) {
        cout << n << " ";
    }

    cout << endl;
    // Output: After erasing 20: 10 30 40

    // empty() checks whether the set is empty
    cout << "Is empty? " << numbers.empty() << endl;
    // Output: 0 (false)

    // clear() removes all elements
    numbers.clear();

    cout << "Size after clear: " << numbers.size() << endl;
    // Output: 0

    return 0;
}
/*

### Expected Output

```text
Set elements: 10 20 30 40
Size: 4
Count of 20: 1
Count of 50: 0
30 exists in the set
After erasing 20: 10 30 40
Is empty? 0
Size after clear: 0
```
*/