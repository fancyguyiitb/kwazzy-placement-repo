#include <bits/stdc++.h>
using namespace std;

class Solution {
  public:
    // NOTE: must use >=/<= (inclusive), not strict >/< — with strict comparisons, whenever two of
    // the three values are EQUAL, neither "a is between b,c" nor "b is between a,c" can ever fire
    // (both require strict inequality on both sides), so the code falls through to `return c` even
    // when c isn't the true median. Confirmed via brute-force testing over all (a,b,c) in [-3,3]:
    // the strict-comparison version mismatches the true median in 42/343 cases (e.g. a=5,b=5,c=10
    // has true median 5, but the strict version returns c=10); the inclusive version matches in
    // every case.
    int middle(int a, int b, int c) {
        //if a lies between b and c
        if((a >= b && a <= c) || (a <= b && a >= c))
            return a;
        //if b lies between a and c
        if((b >= a && b <= c) || (b <= a && b >= c))
            return b;
        else
            return c;
    }
};