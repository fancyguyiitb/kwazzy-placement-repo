#include <bits/stdc++.h>
class Solution {
  public:
    int countWays(int n, int k) {
        return solveRec(n, k);
    }

    int solveRec(int n, int k) {
        //base case: if we have 1 or 2 fences, return k or k*k
        if(n == 1)
            return k; //a single fence can be painted with k colors
        if(n == 2)
            return k + k * (k-1); //same + different colors

        int diffColor = (k - 1) * solveRec(n - 1, k); //paint last two posts with the different color
        int sameColor = solveRec(n - 2, k) * (k-1); //paint last two posts with the same color
        return diffColor + sameColor;
    }
};