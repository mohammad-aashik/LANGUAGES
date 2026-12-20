
#include <iostream>
#include <stack>
using namespace std;

int main(){

    stack<int> s1;
    stack<int> s2;

    int n = 1435;
    int i = 0;

    while(n > 0){
        int digit = n % 10;
        s1.push(digit);
        n = n / 10;
        i++;
    }

    int count = i;

    for(int j = 0; j < count; j++){
        s2.push(s1.top());
        s1.pop();
    }

    for(int j = 0; j < count; j++){
        cout << s2.top() << " ";
        s2.pop();
    }

    return 0;
}
