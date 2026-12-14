#include <bits/stdc++.h>
using namespace std;

class Solution {
  public:
    // Function to sort an array using Heap Sort.
    void heapSort(vector<int>& arr) {
        // Phase 1: build a max-heap in place. Indices n/2..n-1 are all leaves (no children within
        // bounds), so they're already trivially valid heaps — only n/2-1 down to 0 need heapifying,
        // and processing them in decreasing index order guarantees each node's children are already
        // valid sub-heaps by the time it's heapified.
        int n = arr.size();
        for(int i = n / 2 - 1; i >= 0; i--) {
            heapify(arr, n, i);
        }

        // Phase 2: repeatedly swap the max (root) to the end of the still-unsorted region, shrink
        // that region by one, and re-heapify the root — this is exactly "selection sort using a
        // heap to find the max in O(log n) instead of O(n)".
        int size = n;
        while(size > 1) {
            //swap the first element with the last element
            swap(arr[0], arr[size - 1]);
            size--;
            heapify(arr, size, 0); //build max heap again for the reduced size
        }
    }

    // Sift the element at index i DOWN into its correct position, assuming both of its subtrees
    // (rooted at 2i+1 and 2i+2) are already valid max-heaps — only the node at i itself might be
    // out of place.
    void heapify(vector<int> &arr, int n, int i) {
        int left = 2 * i + 1;
        int right = 2 * i + 2;
        int largest = i;

        if(left < n && arr[left] > arr[largest]) {
            largest = left;
        }
        if(right < n && arr[right] > arr[largest]) {
            largest = right;
        }

        if(largest != i) {
            swap(arr[i], arr[largest]);
            heapify(arr, n, largest); //recursively heapify the affected sub-tree
        }
    }
};