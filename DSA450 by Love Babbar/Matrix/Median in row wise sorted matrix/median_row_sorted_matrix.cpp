#include <bits/stdc++.h>
using namespace std;

class Solution {
  public:
    // Binary search on the ANSWER VALUE (not on array indices): the matrix's actual values are
    // never fully sorted end-to-end, but "how many elements are <= x" is a monotonically
    // non-decreasing function of x — which is exactly the property binary search needs, regardless
    // of whether the underlying data itself is laid out in a searchable order.
    int median(vector<vector<int>> &mat) {
        //fidn min and max elements from the row wie sorted matrix
        int n = mat.size();
        int m = mat[0].size();
        int low = INT_MAX, high = INT_MIN;
        for(int i=0; i <n; i++) {
          low = min(low, mat[i][0]);  //smallest possible value overall: smallest row-start
          high = max(high, mat[i][m-1]);  //largest possible value overall: largest row-end
        }

        //apply binary search, and find first occurence where count of elements less than or equal to mid is greater to n*m/2
        // this finds the smallest value x such that at least (n*m/2 + 1) elements are <= x, which
        // is exactly the median position when n*m is odd (the standard assumption for this problem)
        while(low <= high) {
          int mid = low + (high - low)/2;

          int cnt = countLessThanEq(mat, mid);

          if(cnt <= (n*m)/2) {
            low = mid + 1;  //not enough elements <= mid yet; the median must be larger
          } else {
            high = mid - 1;  //mid already has enough elements <= it; try a smaller candidate
          }
        }

        return low;
    }

    // each row is individually sorted, so binary search (upper_bound) within a row is valid —
    // summing "count of elements <= x" across every row gives the total count in O(n log m)
    // instead of an O(n*m) full scan
    int countLessThanEq(vector<vector<int>> &mat, int x) {
      int cnt = 0;
      for(auto row : mat) {
        cnt += upper_bound(row.begin(), row.end(), x) - row.begin(); //upper bound return the first element which is greater than x, so the index of that element will be the count of elements less than or equal to x
      }
      return cnt;
    }
};
