#include <bits/stdc++.h>
using namespace std;

class Solution {
    public:
        // Divide and conquer: recursively sort the left half [l, mid] and right half [mid+1, r]
        // independently, then merge the two now-sorted halves back together.
        void mergeSort(vector<int> &arr, int l, int r) {
            if(l >= r) return; // 0 or 1 elements are trivially already sorted
            int mid = l + (r - l) / 2;
            mergeSort(arr, l, mid);
            mergeSort(arr, mid + 1, r);
            merge(arr, l, mid, r);
        }

        // Merges two ALREADY-SORTED adjacent ranges arr[l..mid] and arr[mid+1..r] into one sorted
        // range, using a temporary buffer (can't merge safely in place without one, since writing
        // into arr[l..] would overwrite values still needed from either half).
        void merge(vector<int> &arr, int l, int mid, int r) {
            vector<int> temp;
            int i = l, j = mid + 1;
            while(i <= mid && j <= r) {
                if(arr[i] <= arr[j]) {
                    temp.push_back(arr[i]);
                    i++;
                } else {
                    temp.push_back(arr[j]);
                    j++;
                }
            }
            // copy whatever's left of either half — at most one of these two loops does anything,
            // since the main merge loop above only stops once one side is fully exhausted
            while(i <= mid) {
                temp.push_back(arr[i]);
                i++;
            }
            while(j <= r) {
                temp.push_back(arr[j]);
                j++;
            }
            // write the merged result back into arr[l..r] (temp is offset from 0, arr's range
            // starts at l, hence the l + k index translation)
            for(int k = 0; k < temp.size(); k++) {
                arr[l + k] = temp[k];
            }
        }
};