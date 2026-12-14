#include <bits/stdc++.h>
using namespace std;

class Solution {
  public:
    // Divide and conquer: partition around a pivot so everything smaller ends up to its left and
    // everything larger to its right (the pivot itself lands in its final sorted position), then
    // recursively sort each side independently — unlike merge sort, there's no merge step needed
    // afterward, since partitioning already guarantees the two sides never need to interleave.
    void quickSort(vector<int> &arr, int start, int end) {
        if(start >= end) // 0 or 1 elements are trivially sorted
            return;

        int pivotIndex = partition(arr, start, end);
        // Recursively sort the left and right subarrays
        quickSort(arr, start, pivotIndex - 1);
        quickSort(arr, pivotIndex + 1, end);
    }

    // Lomuto partition scheme: scan left to right, maintaining the invariant that everything in
    // arr[start..i] is already known to be < pivot. Each time a smaller element is found, it's
    // swapped into the next slot just past that boundary, extending it by one.
    int partition(vector<int> &arr, int start, int end) {
        int pivot = arr[end]; // Choose the last element as the pivot
        int i = start - 1; // boundary: arr[start..i] are all < pivot so far

        for(int j = start; j < end; j++) {
            if(arr[j] < pivot) {
                i++;
                swap(arr[i], arr[j]); // Swap if the current element is smaller than the pivot
            }
        }
        swap(arr[i + 1], arr[end]); // Place the pivot in the correct position
        return i + 1; // Return the index of the pivot
    }
};
