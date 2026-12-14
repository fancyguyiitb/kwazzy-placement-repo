# Activity Selection Problem

## Problem

Given the start and finish times of `n` activities, find the maximum number of activities that can be performed by a single person, assuming they can only work on one activity at a time (no overlapping).

Example:

```text
start  = [1, 3, 0, 5, 8, 5]
finish = [2, 4, 6, 7, 9, 9]
→ max activities = 4   (select (1,2), (3,4), (5,7), (8,9))
```

---

## Intuition

The classic greedy strategy: always sort activities by **finish time**, and always pick the earliest-finishing activity that's still compatible with everything already selected (i.e. its start time is `>=` the finish time of the last *selected* activity). Finishing earlier always leaves at least as much room open for future activities as any other available choice, which is why greedily picking by finish time is provably optimal (a standard exchange-argument result).

---

## Approach

1. Pair up `(start[i], finish[i])` for every activity, and sort by finish time ascending.
2. The first activity (earliest finish) is always selected — initialize `count = 1` and `lastFinish = intervals[0].second`.
3. For each subsequent activity, if its start time is `>= lastFinish` (compatible with the last *selected* activity), select it: increment `count` and update `lastFinish` to this activity's finish time.
4. Return `count`.

---

## Bug found and fixed

**Compared against the wrong "previous" activity.** The original code checked `intervals[i].first >= intervals[i-1].second` — the finish time of the **previous activity in sorted order**, not the finish time of the last activity that was **actually selected**. Those two differ as soon as some activity gets skipped: every subsequent comparison then wrongly uses a finish time that may be *later* than the true last-selected finish time, causing otherwise-valid activities to be incorrectly rejected.

**Confirmed via a compiled test** with `start=[1,3,0,5,8,5], finish=[2,4,6,7,9,9]`: the correct answer is `4` (selecting `(1,2),(3,4),(5,7),(8,9)`), but the buggy version returned `3` — it skipped `(5,7)` because it compared its start (`5`) against the unselected `(0,6)`'s finish time (`6`) instead of the actually-selected `(3,4)`'s finish time (`4`).

**Fix:** introduced an explicit `lastFinish` variable, updated only when an activity is actually selected, and compared against that instead of `intervals[i-1].second`.

**Re-verified:** 0 mismatches across 2000 randomized trials (comparing against a known-correct reference implementation of the same greedy algorithm), and the classic example above now correctly returns `4`.

---

## Code

```cpp
class Solution {
  public:
    static bool cmp(pair<int, int> &a, pair<int, int> &b) {
        return a.second < b.second; // sort by finish time
    }
    // Greedy: always sort by finish time and always pick the earliest-finishing activity that's
    // still compatible with what's already been picked — finishing earlier always leaves at
    // least as much room for future activities as any other choice would, which is the standard
    // exchange-argument proof behind this greedy strategy being optimal.
    int activitySelection(vector<int> &start, vector<int> &finish) {
        vector<pair<int, int>> intervals;
        for(int i = 0; i < start.size(); i++) {
            intervals.push_back({start[i], finish[i]}); // store finish time and start time as pairs
        }

        //sort according to finish time
        sort(intervals.begin(), intervals.end(), cmp);

        int count = 1; // first activity is always selected

        // BUG FIX: this compared against `intervals[i-1].second` — the PREVIOUS activity in
        // sorted order — instead of the finish time of the last activity ACTUALLY SELECTED.
        // Those differ whenever a previous activity was skipped (not selected): once that
        // happens, every later comparison was wrongly checked against a finish time that's
        // later than the true last-selected finish time, causing valid activities to be
        // incorrectly rejected. Confirmed via a compiled test: start=[1,3,0,5,8,5],
        // finish=[2,4,6,7,9,9] should select 4 activities ((1,2),(3,4),(5,7),(8,9)), but the
        // buggy version returned 3 — it skipped (5,7) because it compared 5 against the
        // unselected (0,6)'s finish time (6) instead of the actually-selected (3,4)'s finish
        // time (4). Fixed by explicitly tracking `lastFinish`, updated only when an activity is
        // actually selected.
        int lastFinish = intervals[0].second;

        for(int i = 1; i < intervals.size(); i++) {
            if(intervals[i].first >= lastFinish) { // if start time of current activity is greater than or equal to finish time of last SELECTED activity
                count++; // select this activity
                lastFinish = intervals[i].second;
            }
        }

        return count;
    }
};
```

---

## Example

Consider `start=[1,3,0,5,8,5]`, `finish=[2,4,6,7,9,9]`:

```text
intervals paired and sorted by finish: (1,2), (3,4), (0,6), (5,7), (8,9), (5,9)

count=1, lastFinish=2 (from (1,2))

i=1: (3,4): start 3 >= lastFinish 2 -> SELECT. count=2, lastFinish=4
i=2: (0,6): start 0 >= lastFinish 4? no -> skip
i=3: (5,7): start 5 >= lastFinish 4 -> SELECT. count=3, lastFinish=7
i=4: (8,9): start 8 >= lastFinish 7 -> SELECT. count=4, lastFinish=9
i=5: (5,9): start 5 >= lastFinish 9? no -> skip
```

`activitySelection(start, finish)` returns **4**.

---

## Complexity

- **Time:** `O(n log n)` — dominated by the sort; the selection pass itself is `O(n)`.
- **Space:** `O(n)` for the `intervals` vector.

---

## Pattern to Remember

```text
activitySelection(start, finish):
  intervals = sorted by finish time
  count = 1; lastFinish = intervals[0].finish
  for i from 1 to n-1:
    if intervals[i].start >= lastFinish:
      count++
      lastFinish = intervals[i].finish   (update ONLY when actually selected)
  return count
```

### Key Idea

> **Any greedy interval-scheduling algorithm must track the finish time of the last ACCEPTED choice, not just the previous candidate in sorted order — once any candidate gets rejected, "the previous one in the list" and "the last one actually kept" diverge, and comparing against the wrong one silently drops valid later choices.**
