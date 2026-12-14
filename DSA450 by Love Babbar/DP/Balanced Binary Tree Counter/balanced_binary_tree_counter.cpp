#include <bits/stdc++.h>
using namespace std;

class Solution {
  public:
    int countBT(int h) {
        // code here
        return solveRec(h);
    }

    int solveRec(int h) {
        // base cases: an empty tree (h=0) and a single node (h=1) are each exactly 1 balanced tree
        if(h == 0 || h == 1)
            return 1;

        //left and right subtrees can have heights (h-1, h-1), (h-1, h-2) or (h-2, h-1), and the total number of trees is the product of the number of trees in the left and right subtrees for each case
        // left = count of balanced trees of height h-1, right = count of balanced trees of height h-2
        // (an AVL-balanced tree of height h needs its two subtrees' heights to differ by at most 1,
        // so one subtree is height h-1 and the other is either h-1 or h-2)
        int left = solveRec(h - 1);
        int right = solveRec(h - 2);

        // 3 shape combinations for the subtree heights, each contributing a product of counts:
        //   (h-1, h-1) -> left * left        one way to pick each subtree independently
        //   (h-1, h-2) -> left * right        \_ symmetric, so doubled together
        //   (h-2, h-1) -> right * left        /
        return left * left + 2 * left * right;

        // NOTE: this is plain (unmemoized) recursion — solveRec(h-1) and solveRec(h-2) each recurse
        // further and overlap heavily, so this is exponential in h. Caching solveRec(h) in a dp[]
        // array (or building it bottom-up from h=0) would bring it down to O(h).
    }
};