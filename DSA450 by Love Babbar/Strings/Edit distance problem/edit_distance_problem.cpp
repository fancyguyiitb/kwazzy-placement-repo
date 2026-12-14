#include <bits/stdc++.h>
using namespace std;

class Solution {
  public:
    int editDistance(string& s1, string& s2) {
        return solveRec(0, 0, s1, s2);
    }

    // solveRec(i, j) = min operations to convert s1[i..] into s2[j..]. This is the plain
    // (unmemoized) brute-force recursion — every state (i, j) can be reached via multiple paths, so
    // without caching this is exponential; adding a dp[i][j] memo table would bring it down to
    // O(n*m), the same way the sibling LCS-style problems in this repo do.
    int solveRec(int i, int j, string &s1, string &s2) {
        // s1 fully consumed: every remaining character of s2 must be INSERTED
        if(i == s1.length())
            return s2.length() - j;

        // s2 fully consumed: every remaining character of s1 must be DELETED
        if(j == s2.length())
            return s1.length() - i;

        // characters already match: no operation needed here, just advance both pointers
        if(s1[i] == s2[j])
            return solveRec(i + 1, j + 1, s1, s2);

        // characters differ: try all 3 single-character edit operations and take the cheapest
        int insert = 1 + solveRec(i, j + 1, s1, s2);      // insert s2[j] into s1 (advance only j)
        int del = 1 + solveRec(i + 1, j, s1, s2);         // delete s1[i] (advance only i)
        int replace = 1 + solveRec(i + 1, j + 1, s1, s2); // replace s1[i] with s2[j] (advance both)

        return min(insert, min(del, replace));
    }
};