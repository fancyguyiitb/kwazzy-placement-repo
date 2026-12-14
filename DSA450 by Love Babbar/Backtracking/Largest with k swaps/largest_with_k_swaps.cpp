#include <bits/stdc++.h>
using namespace std;

class Solution {
  public:
    // Exhaustive backtracking: try every swap that could possibly improve the number (only
    // swaps that bring a LARGER digit further left ever help — a swap bringing a smaller or
    // equal digit leftward can never increase the number), and recursively try using the
    // remaining swap budget starting after the position just fixed.
    string findMaximumNum(string& s, int k) {
        string ans = s;
        solve(s, k, ans, 0);
        return ans;
    }

    // At each recursion level, `idx` is the leftmost position still open to swapping (positions
    // before it have effectively been "locked in" by earlier choices on this path). Tries every
    // pair (i, j) with i >= idx, j > i where s[j] > s[i] — swapping brings a bigger digit to an
    // earlier position, which is the only kind of swap that can ever increase the number's value.
    void solve(string &s, int k, string &ans, int idx) {
        if(k == 0)
            return;

        //generate all possible swaps for the current index, and recursively call the function for the next index
        for(int i = idx; i < s.size(); i++) {
            for(int j = i + 1; j < s.size(); j++) {
                if(s[j] > s[i]) {
                    swap(s[i], s[j]);

                    //update the answer if the current string is greater than the previous answer
                    if(s > ans)
                        ans = s;

                    //recur for the next index, using one fewer swap, continuing from just after
                    //position i (positions up to and including i are considered settled for this path)
                    solve(s, k - 1, ans, i + 1);

                    //backtrack to the previous state
                    swap(s[i], s[j]);
                }
            }
        }
    }
};