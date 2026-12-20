
#include <iostream>
#include <algorithm>
#include <vector>
using namespace std;

// Print Array
void printArray(int arr[], int n){
    for(int i=0; i<n; i++)
        cout << arr[i] << " ";
    cout << endl;
}

// Swap Values
void swap_values(int &a, int &b){
    int temp = a;
    a = b;
    b = temp;
}

// 1. Bubble Sort
void bubbleSort(int arr[], int n){
    for(int i=0; i<n-1; i++){
        for(int j=0; j<n-i-1; j++){
            if(arr[j] > arr[j+1])
                swap_values(arr[j], arr[j+1]);
        }
    }
}

// 2. Insertion Sort
void insertionSort(int arr[], int n){
    for(int i=1; i<n; i++){
        int key = arr[i];
        int j = i-1;

        while(j>=0 && arr[j]>key){
            arr[j+1] = arr[j];
            j--;
        }
        arr[j+1] = key;
    }
}

// 3. Selection Sort
void selectionSort(int arr[], int n){
    for(int i=0; i<n-1; i++){
        int minindex = i;

        for(int j=i+1; j<n; j++){
            if(arr[j] < arr[minindex])
                minindex = j;
        }
        swap_values(arr[i], arr[minindex]);
    }
}

// 4. Quick Sort
int partition(int arr[], int low, int high){
    int pivot = arr[high];
    int i = low-1;

    for(int j=low; j<high; j++){
        if(arr[j] < pivot){
            i++;
            swap_values(arr[i], arr[j]);
        }
    }

    swap_values(arr[i+1], arr[high]);
    return i+1;
}

void quickSort(int arr[], int low, int high){
    if(low < high){
        int pi = partition(arr, low, high);

        quickSort(arr, low, pi-1);
        quickSort(arr, pi+1, high);
    }
}

// 5. Merge Sort
void merge(int arr[], int low, int mid, int high){
    int n1 = mid - low + 1; 
    int n2 = high - mid;
    int L[n1];
    int R[n2];

    for(int i=0; i<n1; i++)
        L[i] = arr[low+i];

    for(int j=0; j<n2; j++)
        R[j] = arr[mid+1+j];

    int i=0, j=0, k=low;

    while(i<n1 && j<n2)
        arr[k++] = (L[i]<=R[j]) ? L[i++] : R[j++];

    while(i<n1)
        arr[k++] = L[i++];

    while(j<n2)
        arr[k++] = R[j++];
}

void mergeSort(int arr[], int l, int r){
    if(l<r){
        int m = l+(r-l)/2;

        mergeSort(arr, l, m);
        mergeSort(arr, m+1, r);
        merge(arr, l, m, r);
    }
}

// Main Function
int main(){

    int arr[] = {64,25,12,22,11};
    int n = sizeof(arr)/sizeof(arr[0]);

    vector<int> temp(n);

    cout << "Original array: ";
    printArray(arr,n);

    // Bubble Sort
    copy(arr, arr+n, temp.begin());
    bubbleSort(temp.data(),n);
    cout << "Bubble sort: ";
    printArray(temp.data(),n);

    // Insertion Sort
    copy(arr, arr+n, temp.begin());
    insertionSort(temp.data(),n);
    cout << "Insertion sort: ";
    printArray(temp.data(),n);

    // Selection Sort
    copy(arr, arr+n, temp.begin());
    selectionSort(temp.data(),n);
    cout << "Selection sort: ";
    printArray(temp.data(),n);

    // Quick Sort
    copy(arr, arr+n, temp.begin());
    quickSort(temp.data(),0,n-1);
    cout << "Quick sort: ";
    printArray(temp.data(),n);

    // Merge Sort
    copy(arr, arr+n, temp.begin());
    mergeSort(temp.data(),0,n-1);
    cout << "Merge sort: ";
    printArray(temp.data(),n);

    return 0;
}
