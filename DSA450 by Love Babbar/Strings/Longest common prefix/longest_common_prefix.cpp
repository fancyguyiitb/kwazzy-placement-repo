#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    // Vertical scanning: walk character-by-character through strs[0] (an arbitrary reference
    // string — any string would work equally well as the reference, since a common prefix must
    // match all of them anyway), and for each position, check whether every OTHER string still
    // agrees at that same index. Stop at the first disagreement (or the first string that's too
    // short to even have that index).
    string longestCommonPrefix(vector<string>& strs) {
        if(strs.empty())
            return "";

        //check if each character of the first string is present in all other strings at the same index
        string ans = "";
        for(int i = 0; i < strs[0].size(); i++) {
            char ch = strs[0][i];

            for(int j = 1; j < strs.size(); j++) {
                // bounds check first (short-circuits before the out-of-bounds strs[j][i] access):
                // a string shorter than i characters can't possibly share this prefix position
                if(i >= strs[j].size() || strs[j][i] != ch)
                    return ans; //if the current character is not present in even one of the strings, return the answer
            }

            ans += ch;
        }

        return ans;
    }
};