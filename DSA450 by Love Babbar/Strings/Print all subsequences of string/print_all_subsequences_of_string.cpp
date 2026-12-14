#include <bits/stdc++.h>
using namespace std;

// All subsequences (power set) of a string, in sorted order.
// Idea: pick / not-pick recursion. For every character there are 2 choices,
// so there are 2^n subsequences (including the empty one "").
// Time: O(n * 2^n) to build + O(n^2 * 2^n) to sort (2^n strings, log(2^n) = n levels, O(n) per compare)
// Space: O(n) recursion depth, excluding the O(n * 2^n) output
class Solution {
  public:
    vector<string> powerSet(string &s) {
        vector<string> ans;
        solveRec(s, 0, "", ans);
        //recursion gives them in pick-first order, sort for lexicographic order
        sort(ans.begin(), ans.end());
        return ans;
    }

    //i = index of the character we are deciding on, curr = characters picked so far
    //(an index is used instead of s.substr(1): substr returns a temporary that can't bind to string&, and copies O(n) each call)
    void solveRec(string &s, int i, string curr, vector<string> &ans) {
        //base case: decided for every character
        if(i == s.size()) {
            ans.push_back(curr);
            return;
        }

        //pick current character
        solveRec(s, i + 1, curr + s[i], ans);
        //do not pick current character
        solveRec(s, i + 1, curr, ans);
    }
};
