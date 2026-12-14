#include <bits/stdc++.h>
using namespace std;

class Solution {
  public:
    vector<string> findPermutation(string &s) {
        vector<string> ans;
        solve(0, s, ans);

        // BUG FIX: swap-based backtracking does NOT generate permutations in lexicographic
        // order (e.g. for "ABC" it produces ABC, ACB, BAC, BCA, CBA, CAB — "CBA" before "CAB"),
        // since swapping characters into place doesn't preserve sorted order the way a
        // "try remaining characters in sorted order" approach would. Confirmed via a compiled
        // test (is_sorted() on the raw output returned false). This problem expects the result
        // sorted lexicographically, so sort explicitly at the end — same fix as the sibling
        // "Distinct permutations of a string" file in Strings/, which has the identical algorithm
        // and the identical bug.
        sort(ans.begin(), ans.end());
        return ans;
    }

    void solve(int idx, string &s, vector<string> &ans) {
        if(idx >= s.size()) {
            ans.push_back(s);
            return;
        }

        unordered_set<char> seen; // to avoid duplicates at this level of recursion
        for(int i = idx; i < s.size(); i++) {
            if(seen.find(s[i]) != seen.end())
                continue; // skip duplicate characters

            seen.insert(s[i]);
            //swap the current index with the loop index to fix one character and permute the rest
            swap(s[idx], s[i]);
            //recurively call for the next index
            solve(idx + 1, s, ans);
            swap(s[idx], s[i]); // backtrack
        }
    }
};