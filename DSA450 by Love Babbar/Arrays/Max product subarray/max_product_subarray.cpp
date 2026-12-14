#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    // returns {maxProduct, startIndex, endIndex}
    vector<int> maxProduct(vector<int> &arr) {
        int n = arr.size();

        int ans = INT_MIN;

        int pref = 1, suff = 1;

        // Starting indices of current prefix/suffix products
        int prefStart = 0, suffStart = 0;
        int ansStart = 0, ansEnd = 0;

        for(int i = 0; i < n; i++) {

            // If previous product was broken by zero,
            // the new subarray starts here.
            if(pref == 0) {
                pref = 1;
                prefStart = i; //we start a new prefix product from index i
            }

            if(suff == 0) {
                suff = 1;
                suffStart = n - i - 1; //we start a new suffix product from index n-i-1
            }

            // Extend prefix
            pref *= arr[i];

            // Extend suffix
            suff *= arr[n - i - 1];

            // Prefix gives a new maximum
            if(pref > ans) {
                ans = pref;
                ansStart = prefStart; //ans starts from the current prefix start index
                ansEnd = i; //ans ends at the current index i
            }

            // Suffix gives a new maximum
            if(suff > ans) {
                ans = suff;
                ansStart = n - i - 1; //ans starts from the current suffix start index
                ansEnd = suffStart; //ans ends at the current suffix start index
            }
        }

        return {ans, ansStart, ansEnd};
    }
};