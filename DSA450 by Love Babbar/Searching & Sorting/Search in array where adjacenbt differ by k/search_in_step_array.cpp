#include <bits/stdc++.h>
using namespace std;

class Solution {
  public:
    // Since adjacent elements differ by at most k, arr[idx] can change by at most k per step — so
    // to go from arr[idx] to a value as far away as x, at LEAST |arr[idx]-x|/k steps are needed.
    // That means every index closer than that many steps ahead is provably too close to possibly
    // equal x yet, so they're all safe to skip in one jump (max(1, ...) guarantees at least one
    // step of progress even when the divided distance rounds down to 0, e.g. arr[idx] is already
    // close to x but not equal).
    int findStepKeyIndex(vector<int>& arr, int k, int x) {
        int idx = 0;
        while(idx < arr.size()) {
            //check if the current element is equal to x
            if(arr[idx] == x)
                return idx;

            //increment the index by the absolute difference of the current element and x divided by k
            idx += max(1, abs(arr[idx] - x) / k);
        }

        return -1; //x is not found in the array
    }
};