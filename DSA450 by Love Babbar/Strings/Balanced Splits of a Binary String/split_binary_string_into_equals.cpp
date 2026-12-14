#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    // Counts are kept CUMULATIVE from the very start of s (not reset after each split) — that's
    // deliberate, not a bug: whenever the running totals are equal, everything since the LAST such
    // equal point must itself have contributed an equal number of 0s and 1s (since the running
    // difference returned to the same value), so that stretch is a valid balanced piece on its own.
    // Splitting greedily at every such point maximizes the total piece count.
    int maxSubStr(string &s) {
        int count = 0;
        int zeroes = 0, ones = 0;
        for (char c : s) {
            if (c == '0') {
                zeroes++;
            } else {
                ones++;
            }
            if (zeroes == ones) {
                count++; //at every point where zeroes and ones are equal, we can split the string into two parts
            }
        }

        if (zeroes != ones) {
            return -1; //if the number of zeroes and ones are not equal, we cannot split the string into two equal parts
        }

        return count;
    }};