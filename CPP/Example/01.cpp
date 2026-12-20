#include <bits/stdc++.h>
using namespace std;

void quickSort(vector<int>& arr, int left, int right) {
    while (left < right) {
        int mid = left + (right - left) / 2;
        int pivot = arr[mid];

        int i = left;
        int j = right;

        while (i <= j) {
            while (arr[i] < pivot) i++;
            while (arr[j] > pivot) j--;

            if (i <= j) {
                swap(arr[i], arr[j]);
                i++;
                j--;
            }
        }

        if (left < j) {
            quickSort(arr, left, j);
        }
        left = i;
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    vector<int> arr(n);
    for (int i = 0; i < n; i++) {
        cin >> arr[i];
    }

    quickSort(arr, 0, n - 1);

    for (int i = 0; i < n; i++) {
        if (i) cout << ' ';
        cout << arr[i];
    }
    cout << '\n';

    return 0;
}