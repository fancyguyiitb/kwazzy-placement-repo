# Merge Overlapping Intervals

Merges all overlapping intervals in a list, returning a list of disjoint intervals covering all the ranges in the input.

## Class: `Solution`

| Member | Description |
|---|---|
| `vector<vector<int>> merge(vector<vector<int>>& intervals)` | Sorts intervals by start time, then merges any that overlap. |

## How it works

1. Sort `intervals` by starting time.
2. Iterate through the sorted intervals, maintaining a `merged` result list:
   - If `merged` is empty or the last merged interval's end is before the current interval's start, there's no overlap — append the current interval.
   - Otherwise, the intervals overlap — extend the last merged interval's end to `max(last.end, current.end)`.
3. Return `merged`.

## Complexity

- Time: O(N log N) for the sort, O(N) for the merge pass
- Space: O(N) for the output (O(log N) / O(N) for the sort depending on implementation)

## Note

[merge_overlapping_intervals.cpp:4](merge_overlapping_intervals.cpp#L4) has a typo — `vector<vector<>int>> merged;` — which won't compile. It should be `vector<vector<int>> merged;`.
