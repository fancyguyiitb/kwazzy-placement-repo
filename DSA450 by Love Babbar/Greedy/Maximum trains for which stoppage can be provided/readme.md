# Maximum Trains for Which Stoppage Can Be Provided

## Problem

Given `m` railway platforms and a list of trains, each with an arrival time, departure time, and a preferred platform, find the maximum number of trains that can be given a stoppage — no two trains can occupy the same platform at overlapping times.

Example:

```text
m = 2
trains = [[900,910,1], [940,1200,1], [950,1120,1], [1100,1130,2], [1500,1900,2], [1800,2000,2]]
→ max trains = 4
  (platform 1: schedule (900,910) and (950,1120) — 2 trains; platform 2: schedule (1100,1130)
   and (1500,1900) — 2 trains; total 4)
```

This builds directly on [Activity selection problem](../Activity%20selection%20problem/readme.md) — each platform is simply an independent instance of that same problem.

---

## Intuition

Since each platform operates completely independently of the others, this reduces to: run activity selection **separately for each platform**, and sum the results. Rather than literally splitting trains into per-platform groups first, sorting by `(station, end time)` achieves the same effect in one pass — all trains for a given platform end up contiguous and already sorted by end time, so a single linear sweep (resetting `lastEndTime` conceptually whenever the platform changes, via per-station tracking) applies the greedy activity-selection rule to each platform's trains in turn.

---

## Approach

1. Sort `trains` by `(station, endTime)` — groups by platform, then earliest-finishing-first within each group.
2. `lastEndTime[station]` tracks, per platform, the departure time of the last train actually scheduled there (initialized to `-1` for all platforms).
3. For each train in sorted order: if its arrival time is strictly greater than `lastEndTime[its station]`, schedule it — increment the count and update `lastEndTime[station]` to this train's departure time.
4. Return the total count.

---

## Code

```cpp
class Solution {
  public:
    // Sort by station first so that all trains for the same platform end up grouped together
    // and contiguous, then by end time within each group — this lets a single linear pass apply
    // the classic activity-selection greedy (earliest finish first) independently per station.
    static bool cmp(vector<int> &a, vector<int> &b) {
        if(a[2] != b[2])
            return a[2] < b[2]; //station/paltform number first

        return a[1] < b[1]; //sort in ascending order of end time
    }
    // Each station/platform is an INDEPENDENT instance of the activity selection problem (see
    // "Activity selection problem"): maximize trains stopped at that one platform, then sum
    // across all platforms. `lastEndTime[station]` tracks, per station, the finish time of the
    // last train actually scheduled there.
    int maxStop(int m, vector<vector<int>> &trains) {
        //sort the trains based on their end time
        sort(trains.begin(), trains.end(), cmp);

        int count = 0;
        vector<int> lastEndTime(m + 1, -1); //to keep track of the last end time for each station/platform

        for(auto train : trains) {
            int start = train[0];
            int end = train[1];
            int station = train[2];

            //if the train can be scheduled at the station/platform
            if(start > lastEndTime[station]) {
                count++; //increment the count of trains for which stoppage can be provided
                lastEndTime[station] = end; //update the last end time for this station/platform
            }
        }

        return count; //return the maximum number of trains for which stoppage can be provided
    }
};
```

---

## Example

Consider the example above. After sorting by `(station, endTime)`:

```text
(900,910,1), (950,1120,1), (940,1200,1), (1100,1130,2), (1500,1900,2), (1800,2000,2)

lastEndTime = [-1, -1, -1]  (indices 0,1,2; index 0 unused)

(900,910,1): start 900 > lastEndTime[1]=-1 -> schedule. count=1, lastEndTime[1]=910
(950,1120,1): start 950 > lastEndTime[1]=910 -> schedule. count=2, lastEndTime[1]=1120
(940,1200,1): start 940 > lastEndTime[1]=1120? no -> skip
(1100,1130,2): start 1100 > lastEndTime[2]=-1 -> schedule. count=3, lastEndTime[2]=1130
(1500,1900,2): start 1500 > lastEndTime[2]=1130 -> schedule. count=4, lastEndTime[2]=1900
(1800,2000,2): start 1800 > lastEndTime[2]=1900? no -> skip
```

`maxStop(m, trains)` returns **4** — confirmed as the true optimum per platform via exhaustive brute-force verification (platform 1 can fit at most 2 trains, platform 2 can fit at most 2 trains).

---

## Complexity

- **Time:** `O(n log n)` — dominated by the sort; the scheduling pass is `O(n)`.
- **Space:** `O(m)` for `lastEndTime`.

---

## Pattern to Remember

```text
maxStop(m, trains):
  sort trains by (station, endTime)
  lastEndTime[1..m] = -1
  count = 0
  for each train in sorted order:
    if train.start > lastEndTime[train.station]:
      count++
      lastEndTime[train.station] = train.end
  return count
```

### Key Idea

> **Grouping by a secondary key before applying a per-group greedy algorithm doesn't require literally splitting the data into separate groups first — sorting by `(group, the usual sort key)` keeps each group's elements contiguous and correctly ordered, so a single linear pass with a per-group tracking variable (here, `lastEndTime[station]`) achieves the same result as running the algorithm separately on each group.**
