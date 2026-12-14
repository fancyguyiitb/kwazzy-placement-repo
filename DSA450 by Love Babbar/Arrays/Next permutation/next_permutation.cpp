#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    void nextPermutation(vector<int>& nums) {
        int n = nums.size();
        int pivot = -1;

        // find pivot: rightmost index i where nums[i] < nums[i+1] (the rightmost "ascent"). Because
        // we scan from the right, everything strictly after `pivot` is guaranteed to be in
        // non-increasing order — that's exactly what makes the two steps below work.
        for (int i = n - 2; i >= 0; i--) {
            if(nums[i] < nums[i + 1]) {
                pivot = i;
                break;
            }
        }

        if(pivot == -1) {
            // no ascent anywhere: the whole array is the last (fully descending) permutation, so
            // wrap around to the first (fully ascending) one
            reverse(nums.begin(), nums.end());
            return;
        }

        // find the smallest element to the right of pivot that's still greater than nums[pivot].
        // Since the suffix after pivot is non-increasing, scanning it from the right (smallest
        // values first) and stopping at the first value > nums[pivot] finds exactly that smallest
        // qualifying value — this is the minimal increase to nums[pivot] that still moves forward.
        for(int i=n-1; i>pivot; i--) {
            if(nums[i] > nums[pivot]) {
                swap(nums[i], nums[pivot]);
                break;
            }
        }

        // the suffix after pivot is still non-increasing after the swap; reversing it makes it
        // ascending, which is the smallest possible arrangement of those elements — combined with
        // the minimally-increased nums[pivot], this gives the overall NEXT permutation
        reverse(nums.begin() + pivot + 1, nums.end());

        return;
    }
};