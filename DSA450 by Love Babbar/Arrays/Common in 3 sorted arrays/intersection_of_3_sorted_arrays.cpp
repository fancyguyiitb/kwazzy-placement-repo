#include <bits/stdc++.h>
using namespace std;
class Solution {
  public:
    // 3-way generalization of the 2-array sorted intersection merge: three pointers, always
    // advancing whichever one(s) point at the current triple's minimum value, since that array's
    // current element can't possibly match anything further along in the other two (sorted) arrays.
    vector<int> commonElements(vector<int> &a, vector<int> &b, vector<int> &c) {
        int n1 = a.size(), n2 = b.size(), n3 = c.size();
        int i = 0, j = 0, k = 0;
        vector<int> ans;

        while( i < n1 && j < n2 && k < n3) {
            if(a[i] == b[j] && b[j] == c[k]) {
                // common value found in all three; dedupe against the last pushed value (handles
                // runs of the same value repeated within one or more of the arrays) and always
                // advance all three pointers unconditionally, regardless of whether it was pushed
                if(ans.empty() || ans.back() != a[i])
                    ans.push_back(a[i]);
                ++i;
                ++j;
                ++k;
            }
            else {
                // not a 3-way match: advance whichever pointer(s) sit at the smallest of the three
                // current values (only one branch fires per iteration even if two arrays tie for the
                // minimum — the other tied pointer will get its turn to advance on a later iteration
                // once the remaining array also reaches that same value)
                int minimum = min(a[i], min(b[j], c[k]));
                if(a[i] == minimum)
                    ++i;
                else if(b[j] == minimum)
                    ++j;
                else
                    ++k;
            }
        }
        return ans;
    }
};