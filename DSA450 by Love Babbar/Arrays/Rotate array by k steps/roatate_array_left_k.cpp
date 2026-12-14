#include <bits/stdc++.h>
using namespace std;

class Solution {
    public:
        // "Reversal algorithm": reversing the whole array puts every element in the position it
        // would end up at after rotation, but each of the two final blocks is itself backwards —
        // reversing each block back undoes just that local reversal, leaving a correct rotation.
        void rotateArrayLeftK(vector<int> &arr, int k) {
            int n = arr.size();
            k = k % n; // Handle cases where k is greater than n

            //reverse whole array
            reverse(arr.begin(), arr.end());
            //reverse first n-k elements (these end up as the tail of the left-rotated array)
            reverse(arr.begin(), arr.begin() + n - k);
            //reverse last k elements (these end up as the head of the left-rotated array)
            reverse(arr.begin() + n - k, arr.end());
        }
};