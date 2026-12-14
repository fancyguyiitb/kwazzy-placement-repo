#include <bits/stdc++.h>
using namespace std;
//similar to book allocation problem, we have to minimise the maximum time taken by a painter to paint the boards. We can use binary search to find the minimum time required to paint all boards with k painters.
class Solution {
  public:
    // Binary search on the ANSWER (candidate max-time-per-painter), same pattern as the Book
    // Allocation Problem: as the time cap increases, the number of painters needed to stay under it
    // only ever decreases (monotonic), so search for the smallest cap where that painter count
    // still fits within k.
    int minTime(vector<int>& arr, int k) {
        // code here
        long long low = *max_element(arr.begin(), arr.end()); // no painter can take less than the single longest board
        long long high = accumulate(arr.begin(), arr.end(), 0LL); // one painter doing everything

        while(low <= high) {
            long long mid = low + (high - low) / 2;
            long long reqdPainters = countPainters(arr, mid);
            if(reqdPainters > k) {
                low = mid + 1; // too many painters needed; this cap is too small, allow more time
            } else {
                high = mid - 1; // feasible with this cap; try to do even better
            }
        }

        return low;
    }

    // Greedily determines the minimum number of painters needed so that no painter's total time
    // exceeds maxTime: keep adding boards to the current painter's running total while it fits,
    // otherwise start a new painter.
    long long countPainters(vector<int> &arr, long long maxTime) {
        long long currTime = 0, painters = 1;
        for(int i = 0; i < arr.size(); i++) {
            if(currTime + arr[i] <= maxTime) {
                currTime += arr[i];
            } else {
                painters++;
                currTime = arr[i];
            }
        }
        return painters;
    }
};