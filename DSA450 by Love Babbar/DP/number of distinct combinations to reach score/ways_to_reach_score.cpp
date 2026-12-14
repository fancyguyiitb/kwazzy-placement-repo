#include <bits/stdc++.h>
using namespace std;


class Solution {
  public:
    int countWays(int n) {
        //  coutn ways to make score n using 3, 5 and 10 points. This is a classic unbounded knapsack problem where we can take any number of coins of each denomination.
        // counts UNORDERED combinations (e.g. 3+5 and 5+3 are the same combination), not permutations,
        // because coins are only ever considered from left to right (idx never decreases)
        vector<int> coins = {3, 5, 10};
        return solveRec(0, coins, n);
    }

    int solveRec(int idx, vector<int> &coins, int remaining) {
        // out of coin denominations to try, or overshot the target — this path can't reach 0 exactly
        if(remaining < 0 || idx >= coins.size())
            return 0;

        // exactly hit the target score — this is one valid combination. This check always fires
        // before idx can run out of bounds for the same state, since remaining only ever reaches 0
        // via the `incl` branch below (which keeps idx unchanged and already-valid), never via `excl`.
        if(remaining == 0)
            return 1;

        // include: reuse coins[idx] again (unbounded — idx stays the same, so this coin can be
        // picked any number of times)
        int incl = 0;
        if(remaining - coins[idx] >= 0)
            incl = solveRec(idx, coins, remaining - coins[idx]);
        // exclude: move on to the next denomination, never using coins[idx] again
        int excl = solveRec(idx + 1, coins, remaining);
        return incl + excl;
    }
};