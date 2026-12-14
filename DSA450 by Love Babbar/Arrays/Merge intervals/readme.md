# Merge Intervals

## Problem

Given a list of `intervals` where `intervals[i] = [start, end]`, merge all **overlapping** (or touching) intervals and return the resulting set of non-overlapping intervals.

Examples:

```text
intervals = [[1,3],[2,6],[8,10],[15,18]] → [[1,6],[8,10],[15,18]]
intervals = [[1,4],[4,5]]                → [[1,5]]   (touching intervals count as overlapping)
```

---

## Intuition

Once intervals are **sorted by start time**, any two intervals that overlap (or touch) must be **adjacent** in that sorted order — there's no way for a later interval to overlap an earlier one without also overlapping everything in between. This means a single left-to-right pass is enough: keep a running "current merged interval" (the last one pushed into the answer), and for each next interval, either merge it in (if it overlaps) or start a new merged interval (if it doesn't).

---

## Approach

1. Handle the trivial case: empty input → return `{}`.
2. **Sort `intervals`** by start time (the default `vector<int>` comparison sorts lexicographically, which compares start first — exactly what's needed).
3. Scan each `interval` in sorted order:
   - If `ans` is empty, or the last interval in `ans` ends *before* this one starts (`ans.back()[1] < interval[0]`) — no overlap — push `interval` as a new entry.
   - Otherwise, there's an overlap (or they touch, e.g. `[1,4]` and `[4,5]`): extend the last interval's end to `max(ans.back()[1], interval[1])` — this correctly handles the case where the current interval is *contained within* the last one (e.g. `[1,10]` then `[2,3]`), not just partially overlapping it.
4. Return `ans`.

---

## Code

```cpp
class Solution {
public:
    vector<vector<int>> merge(vector<vector<int>>& intervals) {
        if(intervals.empty())
            return {};
        
        // must be a vector of intervals (vector<vector<int>>), not a flat vector<int> — each element
        // pushed/merged here is itself a 2-element [start, end] interval, not a single number
        vector<vector<int>> ans;

        // Sort the intervals based on the starting time
        sort(intervals.begin(), intervals.end());

        for(auto &interval : intervals) {
            // If the answer is empty or the current interval does not overlap with the last one in ans
            if(ans.empty() || ans.back()[1] < interval[0]) {
                ans.push_back(interval);
            } else {
                // There is an overlap, so we merge the current interval with the last one in ans
                ans.back()[1] = max(ans.back()[1], interval[1]);
            }
        }
        return ans;
    }
};
```

---

## Example

Consider `intervals = [[1,3],[2,6],[8,10],[15,18]]` (already sorted by start):

```text
interval=[1,3]: ans empty -> push -> ans=[[1,3]]
interval=[2,6]: ans.back()[1]=3, interval[0]=2 -> 3<2? no -> overlap -> merge: ans.back()[1]=max(3,6)=6 -> ans=[[1,6]]
interval=[8,10]: ans.back()[1]=6, interval[0]=8 -> 6<8? yes -> no overlap -> push -> ans=[[1,6],[8,10]]
interval=[15,18]: ans.back()[1]=10, interval[0]=15 -> 10<15? yes -> no overlap -> push -> ans=[[1,6],[8,10],[15,18]]
```

`merge` returns **`[[1,6],[8,10],[15,18]]`**.

---

## Complexity

- **Time:** `O(n log n)` — dominated by the initial sort; the merge pass itself is `O(n)`.
- **Space:** `O(n)` for the output (`O(log n)` to `O(n)` extra for the sort's internal space, implementation-dependent).

---

## Pattern to Remember

```text
sort intervals by start
for each interval:
  if ans is empty or ans.back().end < interval.start:  push interval (no overlap)
  else: ans.back().end = max(ans.back().end, interval.end)   (merge; use max, not interval.end, to
                                                                 handle a fully-contained interval)
```

### Key Idea

> **Sorting by start time turns "which intervals overlap" from a pairwise all-to-all comparison into a strictly local, adjacent-only check — once sorted, an interval can only ever need to be compared against the single most recently merged interval, never anything further back.**
