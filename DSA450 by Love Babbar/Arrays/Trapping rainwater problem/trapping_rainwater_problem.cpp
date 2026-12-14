#include <bits/stdc++.h>
using namespace std;

class Solution {
  public:
    int maxWater(vector<int> &arr) {
        int ans = 0;
        int n = arr.size();
        int leftMax = 0, rightMax = 0;
        int left = 0, right = n - 1;

        // Two pointers closing inward: at any point, whichever side has the smaller `max-so-far`
        // is the one whose water level is already fully determined — the taller side's eventual
        // max can only help (never hurt) that shorter side's boundary, so it's always safe to
        // resolve the smaller-max side immediately, without waiting to see the rest of the array.
        while(left < right) {
            //update leftMax and rightMax
            leftMax = max(leftMax, arr[left]);
            rightMax = max(rightMax, arr[right]);

            //if left boundary is smaller, we can trap water at left index
            if(leftMax < rightMax) {
                ans += leftMax - arr[left]; //water trapped above arr[left] is bounded by leftMax
                left++;
            }
            else {
                ans += rightMax - arr[right]; //water trapped above arr[right] is bounded by rightMax
                right--;
            }
        }

        return ans;
    }
};