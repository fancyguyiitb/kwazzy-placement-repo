#include <bits/stdc++.h>
using namespace std;

class Solution {
  public:
    // Only ONE direction of adjustment ever needs considering: raising the smaller elements
    // (+k) and lowering the larger ones (-k) is the only move that can shrink the spread — raising
    // an already-large element or lowering an already-small element can only make the spread worse,
    // so those combinations are correctly never explored here.
    int getMinDiff(vector<int> &arr, int k) {
        //sort the array
        sort(arr.begin(), arr.end());

        //for each index i=1->n-1, we find the maximum and minimum element when we add k to all the elements from 0 to i-1 and subtract k from all the elements from i to n-1.
        int n = arr.size();
        int ans = arr[n - 1] - arr[0]; //initially the difference between max and min element is the answer
        int minElem, maxElem;

        int smallest = arr[0] + k; //smallest element after adding k to all elements from 0 to i-1
        int largest = arr[n - 1] - k; //largest element after subtracting k from all elements from i to n-1
        for(int i = 0; i < n - 1; i++) {
            // heights can't go negative: arr[i+1] is the smallest element that would get -k applied
            // (elements i+1..n-1 all get -k), so if even that smallest one goes negative, this whole
            // split point is invalid and every element after it (all >= arr[i+1], since sorted) would
            // be negative too — skip this i entirely
            if(arr[i + 1] - k < 0)
                continue; //if the next element after subtracting k is negative, we cannot consider this case

            minElem = min(smallest, arr[i + 1] - k); //minimum element after adding k to all elements from 0 to i-1 and subtracting k from all elements from i to n-1

            // NOTE: this check can never actually trigger — since arr is sorted, arr[n-1] >= arr[i+1],
            // so arr[n-1]-k >= arr[i+1]-k, which the check above already guaranteed is >= 0. Kept
            // here defensively / for clarity, but it's redundant with the first check.
            if(largest - k < 0)
                continue; //if the last element after subtracting k is negative, we cannot consider this case

            maxElem = max(arr[i] + k, largest - k); //maximum element after adding k to all elements from 0 to i-1 and subtracting k from all elements from i to n-1


            ans = min(ans, maxElem - minElem);
        }
        return ans;
    }
};