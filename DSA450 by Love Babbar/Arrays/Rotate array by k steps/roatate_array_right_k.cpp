#include <bits/stdc++.h>
using namespace std;

class Solution {
    public:
        // Mirror image of the left-rotate version (see roatate_array_left_k.cpp): same reversal
        // trick, just splitting the array into a k-sized head block and an (n-k)-sized tail block
        // instead of the other way around, since a right rotation moves the LAST k elements to front.
        void rotateArrayRightK(vector<int> &arr, int k) {
            int n = arr.size();
            k = k % n; // Handle cases where k is greater than n
            reverse(arr.begin(), arr.end()); // revese the entire array
            reverse(arr.begin(), arr.begin() + k); // Reverse the first k elements (become the head)
            reverse(arr.begin() + k, arr.end()); // Reverse the remaining n-k elements (become the tail)
        }
};