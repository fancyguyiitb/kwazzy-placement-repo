#include <bits/stdc++.h>
using namespace std;

class Solution {
  public:
    // Any alternating binary string is exactly one of two fixed patterns: "0101..." or "1010...".
    // At every position, a character either matches the "0101..." pattern or matches the "1010..."
    // pattern — never both, never neither (they're bitwise complements of each other at every
    // index). So counting mismatches against ONE pattern is enough: mismatches against the other
    // pattern is automatically n minus that count, no second pass needed.
    int minFlips(string& s) {
        //we can either convert to 0101... or 1010...
        int flips1 = 0; //flips to convert to 0101...
        int n = s.length();

        for(int i=0; i < n; i++) {
            if(i%2 == 0 && s[i] != '0') { //even index, should be 0
                flips1++;
            }
            else if(i%2 == 1 && s[i] != '1') { //odd index, should be 1
                flips1++;
            }
        }

        return min(flips1, n - flips1); //flips to convert to 1010... is n - flips1
    }
};