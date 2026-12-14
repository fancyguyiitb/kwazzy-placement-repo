#include <bits/stdc++.h>
using namespace std;

class Solution {
  public:
    vector<string> findPermutation(string &s) {
        vector<string> ans;
        solve(s, 0, ans);

        // The swap-based backtracking below does NOT generate permutations in lexicographic order
        // (e.g. for "ABC" it produces ABC, ACB, BAC, BCA, CBA, CAB — "CBA" before "CAB"), since
        // swapping characters into place doesn't preserve sorted order the way a fixed-position,
        // "iterate remaining characters in sorted order" approach would. This problem expects the
        // result sorted lexicographically, so sort explicitly at the end.
        sort(ans.begin(), ans.end());
        return ans;
    }

    // At each call, positions [0, idx) are already fixed (finalized for this branch), and we try
    // every distinct character from [idx, end) as the next fixed character at position idx.
    void solve(string &s, int idx, vector<string> &ans) {
        if(idx >= s.size()) {
            ans.push_back(s);
            return;
        }

        // tracks which character values have already been tried at this idx, so that duplicate
        // letters in s (e.g. "AAB") don't generate the same permutation more than once
        set<char> st;

        for(int i = idx; i < s.size(); i++) {
            if(st.find(s[i]) != st.end())
                continue; //avoiding duplicates
            st.insert(s[i]);

            swap(s[i], s[idx]); //bring s[i] into position idx

            solve(s, idx + 1, ans);

            swap(s[i], s[idx]); //backtrack: restore s so sibling iterations see the original order
        }
    }
};