#include <bits/stdc++.h>
using namespace std;
class Solution {
  public:
    void mergeArrays(vector<int>& a, vector<int>& b) {
        int n = a.size();
        int m = b.size();

        //array a is already sorted and array b is also sorted, 
        //a should contain the first n smallest elements and b should contain the last m largest elements
        int i = n - 1; // last index of array a
        int j = 0; // first index of array b

        while(i >= 0 && j < m) {
            if(a[i] > b[j]) {
                swap(a[i], b[j]);
                i--;
                j++;
            } else {
                // Stopping entirely here (not just skipping this pair) is correct, not premature:
                // since `a` is sorted ascending, a[i] <= b[j] here means every remaining a[i'] for
                // i' < i also satisfies a[i'] <= a[i] <= b[j] — so no further swaps could possibly
                // be needed. At this point every element of `a` is already <= every element of
                // `b`; the only thing left is that swapped-in values may have disturbed each
                // array's internal order, which the two sort() calls below clean up.
                break; // since both arrays are sorted, no need to continue if a[i] <= b[j]
            }
        }

        sort(a.begin(), a.end()); // sort array a
        sort(b.begin(), b.end()); // sort array b
    }

    // Shell-sort-style "gap method": treat `a` followed by `b` as one virtual combined array of
    // size n+m (virtual index k maps to a[k] if k<n, else b[k-n]), and repeatedly compare/swap
    // pairs `gap` apart, shrinking the gap each round (like shell sort's gap sequence) until gap
    // reaches 0. i is always < j (since both start `gap` apart and increment together), so exactly
    // one of 3 cases applies at each step: both indices in `a`, i in `a` and j in `b`, or both in
    // `b` — the branches below cover each case by translating the virtual index back to the real
    // array + offset.
    void mergeArraysGapMethod(vector<int> &a, vector<int> &b) {
        int n = a.size();
        int m = b.size();
        int gap = ceil((n + m) / 2.0);

        while(gap > 0) {
            int i = 0;
            int j = gap;

            while(j < (n + m)) {
                if(j < n && a[i] > a[j]) {
                    swap(a[i], a[j]);
                } else if(j >= n && i < n && a[i] > b[j - n]) {
                    swap(a[i], b[j - n]);
                } else if(j >= n && i >= n && b[i - n] > b[j - n]) {
                    swap(b[i - n], b[j - n]);
                }
                i++;
                j++;
            }

            if(gap == 1) {
                gap = 0;
            } else {
                gap = ceil(gap / 2.0);
            }
        }
    }
};