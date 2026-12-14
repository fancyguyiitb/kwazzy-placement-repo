#include <bits/stdc++.h>
using namespace std;

class Solution {
  public:
    int maxSubstring(string &s) {
        //convert string to array of 1 and -1, where 0 is 1 and 1 is -1. Then find the maximum sum subarray of this array. If the maximum sum is negative, return -1.
        // "difference between 0-count and 1-count" for a substring is exactly the sum of this array
        // over that substring, so the original problem reduces directly to maximum subarray sum.
        int n = s.size();
        vector<int> arr(n);
        for(int i=0; i < n; i++) {
            if(s[i] == '0')
                arr[i] = 1;

            else
                arr[i] = -1;
        }

        //using kadane's algorithm to find the maximum sum subarray
        int sum = 0;
        int ans = INT_MIN;
        for(int i=0; i < n; i++) {
            // a negative running sum can only drag down any subarray extended from it, so it's
            // never beneficial to carry it forward — start fresh from the current element instead
            if(sum < 0)
                sum = 0;

            sum += arr[i];

            ans = max(ans, sum);
        }

        // ans only stays INT_MIN if the loop never ran (empty s); for any non-empty s, ans is set to
        // the real best difference, even if that best difference is itself negative (e.g. s = "1"
        // legitimately returns -1, since the only substring "1" has 0 zeros and 1 one)
        return ans == INT_MIN ? -1 : ans;
    }
};