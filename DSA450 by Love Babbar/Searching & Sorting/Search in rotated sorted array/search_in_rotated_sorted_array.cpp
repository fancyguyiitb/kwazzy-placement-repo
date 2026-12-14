#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    int search(vector<int>& nums, int target) {
        if(nums.empty())
            return -1;

        int n = nums.size();

        //first fiind pivot
        int pivot = findPivot(nums);

        //edge case: there is no pivot, simple BS ans
        if(pivot == 0)
            return find(0, n - 1, nums, target);

        //search towards right of pivot
        // must be <= nums.back(), not < — target could legitimately BE the last element, which is
        // still part of the right (pivot..n-1) segment; using strict < wrongly routes that case to
        // the left segment, where the target doesn't exist, causing the search to miss it entirely
        if(target >= nums[pivot] && target <= nums.back())
            return find(pivot, n - 1, nums, target);
        //else search towards left of pivot
        return find(0, pivot - 1, nums, target); 
    }

    int findPivot(vector<int> &arr) {
        //base case: no pivot
        // must be <=, not strict < — for a single-element array, arr[0] == arr.back() (same
        // element), so a strict check fails to recognize "no rotation" here, falls into the binary
        // search below, and (since arr[0] <= arr[mid] is trivially true with only one element)
        // returns pivot = arr.size() — one past the end, causing an out-of-bounds access back in
        // search() when it reads nums[pivot]. Confirmed via testing: nums=[0], target=0 crashes
        // without this fix.
        if(arr[0] <= arr.back())
            return 0;

        int low = 0, high = arr.size() - 1;
        while(low <= high) {
            int mid = low + (high - low) / 2;

            if(arr[0] <= arr[mid])
                low = mid + 1;
            else
                high = mid - 1;
        }

        return low;
    }

    int find(int low, int high, vector<int>& nums, int target) {
        while(low <= high) {
            int mid = low + (high - low) / 2;

            // must return immediately on a match: without this, low/high are never updated in the
            // match branch, so the next iteration recomputes the exact same mid from the same
            // unchanged bounds — an infinite loop that never terminates once the target is found
            if(nums[mid] == target)
                return mid;

            else if(nums[mid] < target)
                low = mid + 1;

            else
                high = mid - 1;
        }

        return -1;
    }
};