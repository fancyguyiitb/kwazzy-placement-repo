#include <bits/stdc++.h>
using namespace std;

class Solution {
  public:
    int inversionCount(vector<int> &arr) {
        int count = 0;
        mergeSort(arr, 0, arr.size() - 1, count);
        return count;
    }

    // standard merge sort, with inversion counting piggybacked onto the merge step; both halves are
    // sorted recursively first, so by the time merge() runs, [start,mid] and [mid+1,end] are each
    // individually sorted, making it possible to count cross-half inversions in O(1) per comparison
    void mergeSort(vector<int> &arr, int start, int end, int &count) {
        if(start >= end)
            return;

        int mid = start + (end - start) / 2;
        mergeSort(arr, start, mid, count);
        mergeSort(arr, mid + 1, end, count);
        merge(arr, start, mid, end, count);
    }

    void merge(vector<int> &arr, int start, int mid, int end, int &count) {
        int i = start, j = mid + 1;
        vector<int> temp;
        while(i <= mid && j <= end) {
            if(arr[i] <= arr[j]) {
                temp.push_back(arr[i]);
                ++i;
            }
            else {
                // since [start,mid] is already sorted, arr[i] > arr[j] means EVERY remaining element
                // from arr[i] to arr[mid] is also > arr[j] (they're all >= arr[i]) — so all of them
                // form an inversion with arr[j] in the original array, counted here in one step
                // instead of one comparison at a time
                count += mid - i + 1; // since arr[i] > arr[j], all elements from arr[i] to arr[mid] will form inversions with arr[j]
                temp.push_back(arr[j]);
                ++j;
            }
        }

        // Copy remaining elements from the left subarray
        while(i <= mid) {
            temp.push_back(arr[i]);
            ++i;
        }
        // Copy remaining elements from the right subarray
        while(j <= end) {
            temp.push_back(arr[j]);
            ++j;
        }

        for(int k=0; k < temp.size(); k++)
            arr[start + k] = temp[k];
    }

};