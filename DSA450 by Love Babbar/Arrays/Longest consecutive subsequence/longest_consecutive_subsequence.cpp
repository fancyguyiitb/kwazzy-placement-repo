#include <bits/stdc++.h>
using namespace std;

class Solution {
  public:
    // O(n) despite the nested loop: the inner while only ever runs for numbers that are the START
    // of a consecutive run (arr[i]-1 not in the set) — every other number is skipped entirely by
    // the outer loop's guard, so across the whole function each element is visited by the inner
    // while loop at most once, no matter how many times the outer loop considers it as arr[i].
    int longestConsecutive(vector<int>& arr) {
        //create set and insert all the elements of the array into it
        unordered_set<int> st(arr.begin(), arr.end());
        int maxLen = 0;

        for(int i=0; i < arr.size(); i++) {
            //find the starting point of the sequence: only count from arr[i] if arr[i]-1 is NOT
            //present, i.e. arr[i] is the smallest element of its run (otherwise this same run would
            //get counted again, starting from its true beginning, when that smaller element is
            //visited by the outer loop — wastefully recounting the same sequence multiple times)
            if(st.find(arr[i] - 1) == st.end()) {
                int currNum = arr[i];
                int currLen = 1;

                //check for the next consecutive elements in the set
                while(st.find(currNum + 1) != st.end()) {
                    currNum++;
                    currLen++;
                }

                //update the maximum length of the sequence found so far
                maxLen = max(maxLen, currLen);
            }
        }
        return maxLen;
    }
};