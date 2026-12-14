#include <bits/stdc++.h>
using namespace std;

class Solution {
  public:
    vector<vector<string>> palinParts(string &s) {
        vector<vector<string>> ans;
        vector<string> path;
        solve(0, s, path, ans);
        return ans;
    }

    // Backtracking: `path` holds the partition built so far. At each index `idx`, try every
    // possible NEXT piece — every substring s[idx..i] for each i from idx to the end — and only
    // recurse into it if that piece is itself a palindrome. Once idx reaches the end of the
    // string, the current path is a complete valid partition.
    void solve(int idx, string &s, vector<string> &path, vector<vector<string>> &ans) {
        if(idx >= s.size()) {
            ans.push_back(path);
            return;
        }

        // Try every possible substring starting at index `idx`
        for(int i = idx; i < s.size(); i++) {
            //if palidnrome, then only go ahead
            if(isPalindrome(s, idx, i)) {
                //push into path
                path.push_back(s.substr(idx, i - idx + 1));

                //recurse for next index
                solve(i + 1, s, path, ans);

                //backtrack by popping the last added substring
                path.pop_back();
            }
        }
    }

    bool isPalindrome(string &s, int start, int end) {
        while(start < end) {
            if(s[start++] != s[end--])
                return false;
        }
        return true;
    }
};