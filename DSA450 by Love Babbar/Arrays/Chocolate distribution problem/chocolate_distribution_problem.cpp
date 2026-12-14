#include <bits/stdc++.h>
using namespace std;

class Solution {
  public:
    int findMinDiff(vector<int>& a, int m) {
        // if there aren't even m packets, m students can't each get one packet at all
        if(m > (int)a.size() || m <= 0)
            return -1;

        int minimumDifference = INT_MAX;
        // Sort the array to ensure that we can find the minimum difference between the maximum and minimum chocolates in any group of m students
        sort(a.begin(), a.end());

        // Iterate through the sorted array and find the minimum difference between the maximum and minimum chocolates in any group of m students
        // Once sorted, the m packets given to students should always be a CONTIGUOUS run of m
        // sorted values — any non-contiguous choice of m packets can only have an equal or larger
        // spread, since skipping over a smaller value to include a larger one (or vice versa) never
        // shrinks max-min. So checking every contiguous window of size m is sufficient.
        for(int i = 0; i + m - 1 < a.size(); i++) {
            int currentDifference = a[i + m - 1] - a[i]; //window is sorted, so this is max - min for the window
            minimumDifference = min(minimumDifference, currentDifference);
        }
        return minimumDifference;
    }
};