# Longest Consecutive Subsequence

## Problem

Given an unsorted array `arr`, find the length of the **longest run of consecutive integers** present in the array (order in the array doesn't matter — just whether each value in the run exists somewhere in `arr`).

Examples:

```text
arr = [100, 4, 200, 1, 3, 2] → 4   (the run 1, 2, 3, 4)
arr = [0, 3, 7, 2, 5, 8, 4, 6, 0, 1] → 9   (0 through 8)
```

---

## Intuition

Sorting first would give `O(n log n)`. A hash set enables an `O(n)` approach instead: put every value into a set for `O(1)` membership checks, then for each number, only bother "counting forward" (`x, x+1, x+2, ...`) if that number is the **start** of its run — i.e. `x - 1` is *not* in the set. This guarantees every consecutive run is only ever counted once, starting from its true beginning, instead of being wastefully re-counted from every element within it.

---

## Approach

1. Insert every element of `arr` into an `unordered_set<int> st` (deduplicates and gives `O(1)` average lookups).
2. For each element `arr[i]`:
   - **Skip unless it's a run-start**: if `arr[i] - 1` exists in `st`, this element is somewhere in the *middle* (or end) of a run — some earlier element will (or already did) count this same run from its true start, so skip it here.
   - Otherwise, `arr[i]` is confirmed to be the smallest element of its run: count forward (`currNum + 1`, `currNum + 2`, ...) as long as each next value is present in `st`, tracking `currLen`.
   - Update `maxLen` with `currLen`.
3. Return `maxLen`.

**Why this is still `O(n)` despite the nested loop**: the inner `while` only ever executes for numbers that pass the run-start check. Every other number in `arr` is skipped by the outer loop's `if` before doing any counting work. Across the *entire* function, each distinct value in the set is visited by the inner `while` loop at most once (when its run is discovered from the true start) — so the total work across all outer-loop iterations combined is still linear, not quadratic.

---

## Code

```cpp
class Solution {
  public:
    // O(n) despite the nested loop: the inner while only ever runs for numbers that are the START
    // of a consecutive run (arr[i]-1 not in the set) — every other number is skipped entirely by
    // the outer loop's guard, so across the whole function each element is visited by the inner
    // while loop at most once, no matter how many times the outer loop considers it as arr[i].
    int longestConsecutive(vector<int>& arr) {
        //create set and insert all the elements of the array into it
        unordered_set<int> st(arr.begin(), arr.end());
        int maxLen = 0;

        for(int i=0; i < arr.size(); i++) {
            //find the starting point of the sequence: only count from arr[i] if arr[i]-1 is NOT
            //present, i.e. arr[i] is the smallest element of its run (otherwise this same run would
            //get counted again, starting from its true beginning, when that smaller element is
            //visited by the outer loop — wastefully recounting the same sequence multiple times)
            if(st.find(arr[i] - 1) == st.end()) {
                int currNum = arr[i];
                int currLen = 1;

                //check for the next consecutive elements in the set
                while(st.find(currNum + 1) != st.end()) {
                    currNum++;
                    currLen++;
                }

                //update the maximum length of the sequence found so far
                maxLen = max(maxLen, currLen);
            }
        }
        return maxLen;
    }
};
```

---

## Example

Consider `arr = [100, 4, 200, 1, 3, 2]`:

```text
st = {100, 4, 200, 1, 3, 2}

i=0 (100): 99 in st? no -> start. currLen=1; 101 in st? no.        maxLen=1
i=1 (4):   3 in st? yes -> skip (not a run start)
i=2 (200): 199 in st? no -> start. currLen=1; 201 in st? no.       maxLen=1
i=3 (1):   0 in st? no -> start. currNum=1, currLen=1
           2 in st? yes -> currNum=2, currLen=2
           3 in st? yes -> currNum=3, currLen=3
           4 in st? yes -> currNum=4, currLen=4
           5 in st? no -> stop                                     maxLen=4
i=4 (3):   2 in st? yes -> skip
i=5 (2):   1 in st? yes -> skip
```

`longestConsecutive` returns **4** — the run `1, 2, 3, 4`.

---

## Complexity

- **Time:** `O(n)` average — building the set is `O(n)`, and the amortized argument above shows the nested loop structure still totals `O(n)` work.
- **Space:** `O(n)` for the hash set.

---

## Pattern to Remember

```text
st = set(arr)
for x in arr:
  if (x - 1) not in st:          // x is the start of its run
    count forward from x while (x+1) is in st
    maxLen = max(maxLen, count)
```

### Key Idea

> **The "only start counting from a true run-start" guard is what turns an apparently `O(n)`-per-element (so `O(n^2)`) nested loop into genuine `O(n)` overall — every element still gets visited, but each run's elements are only ever walked through once, by whichever iteration discovers that run from its smallest value.**
