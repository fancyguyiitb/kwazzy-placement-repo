#include <bits/stdc++.h>
using namespace std;
class Solution {
    public:
        vector<vector<int>> threeSum(vector<int>& nums, int target) {
            //sort the array first
            sort(nums.begin(), nums.end());
            vector<vector<int>> ans;

            int n = nums.size();

            // i only needs to go up to n-3 (inclusive) since j and k need at least 2 more elements
            // after it; if n < 3 the loop condition is immediately false and ans stays empty
            for(int i=0; i <= n-3; i++) {
                //skip duplicates in i: since nums is sorted, any run of equal values at index i
                //would explore the exact same (j, k) search space as the previous i, producing
                //duplicate triplets
                if(i != 0 && nums[i] == nums[i-1])
                    continue;

                int j = i+1, k = n-1;

                while(j < k) {
                    int sum = nums[i] + nums[j] + nums[k];

                    if(sum == target) {
                        ans.push_back({nums[i], nums[j], nums[k]});

                        //skip duplicates in j and k
                        while(j < k && nums[j] == nums[j+1])
                            j++;
                        // k moves DOWNWARD, so its duplicate-run check must compare against the
                        // element BEHIND it (nums[k-1]), not ahead (nums[k+1]) — the original
                        // nums[k+1] check compares against the wrong neighbor (and is also an
                        // out-of-bounds read whenever k is still at n-1, i.e. a match found on the
                        // very first check of this i's while-loop, since nums[n] doesn't exist)
                        while(j < k && nums[k] == nums[k - 1])
                            k--;

                        //increment j and decrement k after pushing the triplet
                        j++;
                        k--;
                    }

                    else if(sum < target) {
                        j++;
                    }
                    else {
                        k--;
                    }
                }
            }
            return ans;
        }
};