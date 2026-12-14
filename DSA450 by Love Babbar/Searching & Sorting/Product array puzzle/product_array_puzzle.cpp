class Solution {
  public:
    // Avoids the naive "divide the full product by arr[i]" approach's fatal flaw (division by
    // zero) by handling zero-count as three distinct cases instead.
    vector<int> productExceptSelf(vector<int>& arr) {
        int n = arr.size();
        //calculate the full product and count zeros (product only accumulates NON-ZERO elements)
        int zeros = 0, product = 1;
        for(int el : arr) {
            if(el == 0)
                ++zeros;
            else
                product *= el;
        }
        
        vector<int> ans(n, 0);
        
        //if there's no zero
        if(zeros == 0) {
            for(int i=0; i<n; i++)
                ans[i] = product / arr[i];
                
            return ans;
        }
        
        //if there's exactly one zero: only the zero's own position has a nonzero "product of
        //everything else" (which is just `product`, the product of all the non-zero elements,
        //since the zero itself is excluded). Every other position's product-of-others still
        //includes the one zero, so it's 0 — already the case, since `ans` defaults to all-0.
        if(zeros == 1) {
            for(int i=0; i<n; i++)
                if(arr[i] == 0)
                    ans[i] = product;

            return ans;
        }
        
        //if there's >= 2 zeros, every position's "product of all others" includes at least one
        //remaining zero, so every answer is 0 — `ans` is already all-zeros from its initialization
        //above and was never modified in this branch, so just return it (NOT an empty vector: the
        //other two branches both return a length-n vector, and returning {} here would silently
        //break that contract for any caller expecting one entry per input element)
        return ans;
    }
};
