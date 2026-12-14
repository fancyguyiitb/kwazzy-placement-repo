#include <bits/stdc++.h>
using namespace std;

// Longest palindromic substring (if several have the max length, return the one that starts first).
// Idea: expand around center. Every palindrome mirrors around a center, which is either
// a character (odd length) or the gap between two characters (even length).
// Try all 2n-1 centers and expand outward while both ends match.
// Time: O(n^2), Space: O(1)
class Solution {
public:
    string longestPalindrome(string &s) {
        int n = s.size();

        if(n <= 1)
            return s;

        int bestStart = 0;
        int bestLen = 1;

        for(int i = 0; i < n; i++) {

            // Odd length palindrome
            int len1 = expand(s, i, i);

            // Even length palindrome
            int len2 = expand(s, i, i + 1);

            int len = max(len1, len2);

            // strictly greater: on a tie keep the earlier palindrome
            if(len > bestLen) {
                bestLen = len;

                // Center depends on whether length is odd/even
                // odd  (center i):          start = i - (len-1)/2
                // even (center i, i+1):     start = i - len/2 + 1, which is the same value
                //                           since (len-1)/2 = len/2 - 1 for even len
                bestStart = i - (len - 1) / 2;
            }
        }

        return s.substr(bestStart, bestLen);
    }

    // grow outward from the center while the ends match, return the palindrome's length
    // (for an even center with s[i] != s[i+1], the loop doesn't run and returns 0)
    int expand(string &s, int left, int right) {

        while(left >= 0 &&
              right < s.size() &&
              s[left] == s[right]) {

            left--;
            right++;
        }

        // We went one step beyond the palindrome
        // palindrome is s[left+1 .. right-1], length = (right-1) - (left+1) + 1
        return right - left - 1;
    }
};