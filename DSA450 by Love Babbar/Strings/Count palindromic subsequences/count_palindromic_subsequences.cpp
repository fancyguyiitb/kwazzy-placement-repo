#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    // Counts palindromic SUBSEQUENCES BY POSITION (i.e. two different index selections that happen
    // to spell the same string both count separately) — not the count of distinct palindrome
    // VALUES. This file only implements the plain (unmemoized) recursion; the same (i, j) range can
    // be reached via multiple call paths, so without a dp[i][j] cache this is exponential.
    int countPS(string &s) {
        return solveRec(s, 0, s.size() - 1);
    }

    // solveRec(i, j) = number of palindromic subsequences within s[i..j]
    int solveRec(string &s, int i, int j) {
        if (i > j) return 0; // empty range: no subsequences at all
        if (i == j) return 1; // single character: itself is the only (trivially palindromic) subsequence
        // If the characters at the ends are the same, we can form a new palindrome by including them.
        // We also add the palindromes formed by the remaining substring.
        if (s[i] == s[j]) {
            // dp[i+1][j] and dp[i][j-1] independently already count every palindromic subsequence
            // that doesn't use BOTH end characters; the "+1" additionally accounts for wrapping
            // s[i] and s[j] around every palindromic subsequence of the inner range s[i+1..j-1]
            // (dp[i+1][j-1] many of them) PLUS the 2-character palindrome "s[i]s[j]" itself — that
            // combined count works out to exactly +1 extra beyond what dp[i+1][j]+dp[i][j-1] already
            // includes, because dp[i+1][j] and dp[i][j-1] both separately already contain every
            // subsequence of the inner range s[i+1..j-1]
            return 1 + solveRec(s, i + 1, j) + solveRec(s, i, j - 1); // Include both characters
        } else {
            // dp[i+1][j] and dp[i][j-1] both count every subsequence of the shared inner range
            // s[i+1..j-1], so simply adding them double-counts that overlap — subtract it back out
            return solveRec(s, i + 1, j) + solveRec(s, i, j - 1) - solveRec(s, i + 1, j - 1); // Exclude both characters and avoid double counting
        }
    }
};