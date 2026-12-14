class Solution {
public:
    // Max product of a NON-EMPTY subset. Key insight: multiply ALL non-zero elements together,
    // then fix up the sign at the end rather than deciding element-by-element whether to include
    // it — every positive element should always be included (never hurts), and whether to
    // include ALL the negatives or all-but-one depends only on whether their count is even or odd.
    long long findMaxProduct(vector<int>& arr) {

        int n = arr.size();

        if(n == 0)
            return 0;

        if(n == 1)
            return arr[0]; // forced to use the only element, whatever its sign

        long long product = 1;
        int negativeCount = 0;
        int zeroCount = 0;

        int maxNegative = INT_MIN;

        for(int x : arr) {

            if(x == 0) {
                zeroCount++;
                continue;
            }

            if(x < 0) {
                negativeCount++;
                maxNegative = max(maxNegative, x);
            }

            product *= x;
        }

        // All elements are zero
        if(zeroCount == n)
            return 0;

        // Odd number of negatives -> the full product of non-zero elements is negative;
        // excluding the LARGEST (closest-to-zero) negative flips it positive while losing the
        // least magnitude, which is always the best fix-up when more than one negative exists
        if(negativeCount % 2 != 0) {

            // Only one non-zero element and it is negative: excluding it (the only fix-up
            // available) would leave an empty product, but since the rest are all zeros, picking
            // any zero instead gives a (better) product of 0 — so 0 beats keeping the lone
            // negative as-is
            if(negativeCount == 1 && zeroCount == n - 1)
                return 0;

            product /= maxNegative;
        }

        return product;
    }
};