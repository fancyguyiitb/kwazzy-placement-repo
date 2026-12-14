#include <bits/stdc++.h>
using namespace std;

class Solution {
  public:
    int minSwaps(vector<int>& arr) {
        int n = arr.size();
        // pair each value with its ORIGINAL index — this is what lets us later check "is the
        // element currently sitting at position idx the one that's actually supposed to be here".
        // NOTE: `vector<pair<int,int>> sortedArr(arr.begin(), arr.end())` does NOT compile — there's
        // no implicit conversion from a plain int to pair<int,int>, so the pairs must be built
        // explicitly.
        vector<pair<int, int>> sortedArr(n);
        for(int i = 0; i < n; i++) {
            sortedArr[i] = {arr[i], i};
        }

        //sort the array based on the first element of the pair
        sort(sortedArr.begin(), sortedArr.end());

        int idx = 0, cnt = 0;
        //compare the original array with the sorted array
        // Cycle-following swaps: if the element currently at `idx` doesn't belong here (its
        // original index != idx), swap it directly into its correct slot (sortedArr[idx].second) —
        // this pulls whatever element WAS at that slot back to idx, to be checked again next
        // iteration. idx only advances once the element actually belonging at idx is in place; each
        // swap places at least one element correctly, so cnt ends up counting exactly the minimum
        // number of swaps needed (equivalent to summing (cycle length - 1) over every permutation
        // cycle in the array).
        while (idx < n) {
            if (sortedArr[idx].second == idx) {
                idx++;
                continue;
            }
            else {
                swap(sortedArr[idx], sortedArr[sortedArr[idx].second]);
                cnt++;
            }
        }

        return cnt;
    }
};