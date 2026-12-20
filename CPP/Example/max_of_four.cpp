#include <iostream>
using namespace std;

// Returns the maximum of four integer arguments.
int max_of_four(int a, int b, int c, int d) {
    int maxVal = a;
    if (b > maxVal) maxVal = b;
    if (c > maxVal) maxVal = c;
    if (d > maxVal) maxVal = d;
    return maxVal;
}

int main() {
    int a, b, c, d;
    // Input is automatically provided one integer per line.
    cin >> a >> b >> c >> d;
    cout << max_of_four(a, b, c, d) << '\n';
    return 0;
}
