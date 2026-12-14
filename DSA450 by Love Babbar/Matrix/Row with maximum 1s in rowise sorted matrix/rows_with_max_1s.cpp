#include <bits/stdc++.h>
using namespace std;

// Row with maximum 1s in a binary matrix where every row is sorted (all 0s, then all 1s).
// Idea: in a sorted row, the 1s form a suffix, so binary search for the first 1
// and count ones = m - firstOneIndex. Keep the row with the largest count.
// Ties go to the smaller row index (strict >). Returns -1 if there are no 1s at all.
// Time: O(n log m), Space: O(1)
class Solution {
public:
    int rowWithMax1s(vector<vector<int>>& arr) {
        int n = arr.size();
        int m = arr[0].size();

        int ans = -1;
        int maxOnes = 0; //starts at 0, so a row needs at least one 1 to be picked

        for(int i = 0; i < n; i++) { //for each row

            // First position containing 1
            // upper_bound(0) = first element > 0, i.e. the first 1 (or m if the row is all 0s)
            int firstOneIndex =
                upper_bound(arr[i].begin(), arr[i].end(), 0)
                - arr[i].begin();

            int ones = m - firstOneIndex; //total number of 1s in this row

            if(ones > maxOnes) { //if this row has more 1s than previous rows
                maxOnes = ones;
                ans = i;
            }
        }

        return ans;
    }
};