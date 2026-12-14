class Solution {
  public:
    // Binary search on the ANSWER (candidate value of x), exploiting that countZeros(x) is
    // monotonically non-decreasing in x — larger x can only have >= as many trailing zeros in x!.
    // Upper bound 5*n is safe: every 5th number contributes at least one factor of 5, so x=5n is
    // guaranteed to already have at least n trailing zeros (countZeros(5n) >= 5n/5 = n).
    int findNum(int n) {
        //we need atleast n factors of 5 to make this work
        int low = 0, high = 5 * n, ans = 0;

        while(low <= high) {
            int mid = low + (high - low)/2;

            if(countZeros(mid) >= n) {
                ans = mid;
                //search in left sub-half as we need smallest
                high = mid - 1;
            }

            else
                low = mid + 1; //search in right sub-half
        }

        return ans;
    }
    // Counts trailing zeros in x! via Legendre's formula: the number of trailing zeros equals the
    // number of times 5 divides into x! as a factor, which is floor(x/5) + floor(x/25) + floor(x/125)
    // + ... (each successive term counts numbers contributing an EXTRA factor of 5, e.g. 25
    // contributes two 5s, not just one). Repeatedly dividing x by 5 and accumulating computes
    // exactly this sum without needing a separate loop per power of 5.
    int countZeros(int x) {
        int count = 0;
        while(x) {
            x = x/5;
            count += x;
        }
        return count;
    }
};