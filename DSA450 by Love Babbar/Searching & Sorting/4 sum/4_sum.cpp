#include <bits/stdc++.h>
using namespace std;

class Solution {
  public:
    // Same nested-two-pointer pattern as 3Sum, extended one level: fix the two smallest elements
    // (i, j) with nested loops, then use two pointers (k, l) for the remaining two — sorting first
    // is what makes both the two-pointer search AND the adjacent-duplicate-skip checks valid at
    // every level (i, j, k, l).
    vector<vector<int>> fourSum(vector<int> &arr, int target) {
        vector<vector<int>> ans;
        int n = arr.size();
        sort(arr.begin(), arr.end());

        for(int i=0; i < n; i++) {
            //avoid duplicates for i
            if(i > 0 && arr[i] == arr[i-1]) 
                continue;

            for(int j=i+1; j < n; j++) {
                //avoid duplicates for j
                if(j != i + 1 && arr[j] == arr[j-1]) 
                    continue;

                int k = j + 1, l = n - 1;

                while(k < l) {
                    // cast to long long before summing: 4 ints near INT_MAX/INT_MIN could overflow
                    // a plain int sum before the comparison against `target` even happens
                    long long sum = (long long)arr[i] + arr[j] + arr[k] + arr[l];

                    if(sum == target) {
                        ans.push_back({arr[i], arr[j], arr[k], arr[l]});
                        k++;
                        l--;

                        //avoid duplicates for k
                        while(k < l && arr[k] == arr[k-1]) 
                            k++;

                        //avoid duplicates for l
                        while(k < l && arr[l] == arr[l+1]) 
                            l--;
                    }

                    else if(sum < target) 
                        k++;

                    else 
                        l--;
                }
            }
        }
        return ans;
    }
};