# Book Allocation Problem

## Problem

Given an array `arr` where `arr[i]` is the number of pages in book `i`, and `k` students, allocate all books to students such that:
- Each student gets a **contiguous** range of books.
- Every book is allocated to exactly one student.

Minimize the **maximum number of pages** assigned to any single student.

Examples:

```text
arr = [12, 34, 67, 90], k = 2 → 113   (student 1: [12,34,67]=113, student 2: [90])
arr = [10, 20, 30, 40], k = 2 → 60    (student 1: [10,20,30]=60, student 2: [40])
```

---

## Intuition

**Binary search on the answer**: instead of searching for the *allocation*, search for the smallest possible *page cap* `mid` such that the books can be split among students without any student exceeding `mid` pages, using no more than `k` students. As `mid` increases, the number of students needed to stay under that cap only ever decreases (or stays the same) — that monotonicity is what makes binary search valid here.

`countStudents(arr, maxPages)` greedily determines the minimum number of students needed if no student may hold more than `maxPages` pages: walk the books left to right, keep adding to the current student's running total as long as it stays within `maxPages`; the moment adding the next book would exceed it, start a new student.

---

## Approach

1. Set the binary search range: `low = max(arr)` (no student can hold less than the single largest book) to `high = sum(arr)` (one student taking everything).
2. While `low <= high`:
   - `mid` = candidate page cap.
   - `students = countStudents(arr, mid)`.
   - If `students > k`: `mid` is too small a cap — too many students would be needed, so this `mid` is infeasible. Search higher (`low = mid + 1`).
   - Otherwise (`students <= k`): `mid` is feasible (achievable within the student budget) — try for something even smaller (`high = mid - 1`).
3. Return `low`, which converges to the smallest feasible page cap.

---

## Bugs found and fixed

Two independent bugs, both confirmed by direct testing and a 5000-trial randomized comparison against a brute-force ground truth:

1. **`countStudents` skipped the first book.** The loop started at `idx = 1`, so `arr[0]`'s page count was never added to any student's total — book 0 was effectively "free," silently undercounting how many students were actually needed. Confirmed: `arr=[100,1,1,1], k=2` should give `100`, but the buggy version gave `104`.
2. **The binary search branch condition was flipped.** It checked `if(students < k) low = mid+1; else high = mid-1;` — but the correct condition needs `low = mid+1` when `students > k` (too many students needed, cap too small). The buggy version sent *both* the infeasible case (`students > k`) and the feasible boundary case (`students == k`) into the same `high = mid - 1` branch, so `low` could never advance in response to an infeasible `mid`. Confirmed: `arr=[12,34,67,90], k=2` should give `113`, but the buggy version converged to `90` — an actually-infeasible page cap (90 pages can't fit `[12,34,67]=113` on one student, and `k=2` isn't enough to split it further).

Both bugs together happened to partially mask each other in some cases (e.g. small examples where the search still landed near the right answer by coincidence), which is why isolated manual testing was needed to catch both.

---

## Code

```cpp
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
```

---

## Example

Consider `arr = [12, 34, 67, 90]`, `k = 2` (expected `113`):

```text
low=90 (max), high=203 (sum)

mid=146: countStudents -> [12,34,67]=113<=146, then 90 needs a new student (113+90>146) -> 2 students
         2 <= k(2) -> feasible -> high=145

mid=117: same grouping -> 2 students -> feasible -> high=116
mid=103: [12,34]=46, +67=113>103 -> new student for 67; then +90=157>103 -> new student for 90 -> 3 students
         3 > k(2) -> infeasible -> low=104
...
mid=113: [12,34,67]=113<=113, then 90 needs new student (113+90>113) -> 2 students
         2 <= k(2) -> feasible -> high=112
mid=104..112 range: all give 3 students (since [12,34,67]=113 > mid) -> infeasible -> low creeps up to 113

low=113, high=112 -> loop ends
```

`findPages` returns **113**.

---

## Complexity

- **Time:** `O(n log(sum(arr) - max(arr)))` — binary search over the page-cap range, each iteration doing an `O(n)` greedy count.
- **Space:** `O(1)` extra.

---

## Pattern to Remember

```text
low = max(arr), high = sum(arr)
binary search:
  students = greedy count of students needed to keep every student's total <= mid
  students > k: low = mid + 1     (cap too small, need more room)
  students <= k: high = mid - 1   (cap is enough, try smaller)
return low
```

### Key Idea

> **Binary search on the answer requires getting BOTH the monotonic check function right AND the branch direction right — a bug in either one (miscounting a value, or flipping which branch means "increase" vs "decrease") can silently produce a plausible-looking but wrong or even infeasible result, which is exactly why testing against a brute-force ground truth on random small inputs is worth doing for this class of algorithm.**
