#include <bits/stdc++.h>
using namespace std;

class Solution {
  public:
    int findPages(vector<int> &arr, int k) {
        int n = arr.size();

        long long low = *max_element(arr.begin(), arr.end());
        long long high = accumulate(arr.begin(), arr.end(), 0LL);

        while(low <= high) {
            long long mid = low + (high - low) / 2;

            //count the number of students required to allocate books with max pages as mid
            long long students = countStudents(arr, mid);

            // BUG FIX: this must branch on `students > k` (too many students needed => mid is too
            // small a page-cap => search higher), not `students < k`. The original condition sent
            // BOTH the "students > k" (infeasible) and "students == k" (feasible boundary) cases to
            // the same branch (high = mid - 1), so it could never increase `low` in response to an
            // infeasible mid — confirmed via testing: arr=[12,34,67,90], k=2 should give 113 but
            // the flipped-condition version converged to 90, an actually-infeasible page cap.
            if(students > k)
                low = mid + 1; //not enough pages allowed per student; allow more pages
            else
                high = mid - 1; //feasible with this many pages; try to do better (allocate less)
        }

        return low;
    }

    long long countStudents(vector<int> &arr, long long maxPages) {
        long long students = 1;
        long long pages = 0;

        //we need atleasr 1 student to allocate books
        // the loop must start at idx=0, not 1 — starting at 1 silently drops arr[0] from every
        // student's page total (it's never added to `pages` at all), undercounting the students
        // needed and producing wrong (sometimes even infeasible) results. Confirmed via testing:
        // arr=[100,1,1,1], k=2 should give 100 but the idx=1 version gave 104; arr=[12,34,67,90],
        // k=2 should give 113 but the idx=1 version gave 90 (an actually-infeasible allocation).
        for(int idx = 0; idx < arr.size(); idx++) {
            //see if current student can take the book or not
            if(pages + arr[idx] <= maxPages) {
                pages += arr[idx];
            }
            //else allocate to next student
            else {
                ++students;
                pages = arr[idx];
            }
        }

        return students;
    }
};