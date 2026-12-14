#include <bits/stdc++.h>
using namespace std;

class Solution {
  public:
    // Binary search on the ANSWER (candidate minimum distance between cows): as the required
    // minimum distance increases, fewer cows can be placed (monotonically) — that's what makes
    // searching for the largest feasible distance valid. Maximizing the minimum separation is the
    // "aggressive" part: cows would fight if placed too close together, so spread them as far
    // apart as possible while still fitting all k of them.
    int aggressiveCows(vector<int> &arr, int k) {
        //sort the distance array
        sort(arr.begin(), arr.end());
        int n = arr.size();
        int low = 1, high = arr[n - 1] - arr[0], ans = -1;

        while(low <= high) {
            int mid = low + (high - low)/2;

            if(isPossible(arr, k, mid)) {
                ans = mid;
                low = mid + 1; //try for a bigger distance
            } else {
                high = mid - 1; //too far apart to fit k cows; try a smaller distance
            }
        }

        return ans;
    }

    // Greedily checks whether k cows can all be placed with at least minDist between every
    // consecutive pair: always place the next cow in the first stall that's far enough from the
    // last placed cow — greedy is optimal here because placing a cow as early as possible only
    // ever leaves MORE room for the remaining cows, never less.
    bool isPossible(vector<int> &arr, int k, int minDist) {
        int cows = 1; //place first cow at arr[0];
        int prevStall = arr[0];

        for(int i = 1; i < arr.size(); i++) {
            if(arr[i] - prevStall >= minDist) {
                //place the cow in this stall
                cows++;
                prevStall = arr[i];
            }
            if(cows >= k) {
                return true; //all cows placed successfully
            }
        }
        //if we reach here, we couldn't place all k cows with at least minDist between them
        return false;
    }
};