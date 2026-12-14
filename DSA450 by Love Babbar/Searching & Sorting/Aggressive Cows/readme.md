# Aggressive Cows

## Problem

Given `n` stall positions in `arr` and `k` cows, place all `k` cows into stalls such that the **minimum distance** between any two cows is as **large as possible** (cows placed too close together would fight — hence "aggressive"). Return that maximum possible minimum distance.

Examples:

```text
arr = [1, 2, 4, 8, 9], k = 3 → 3   (place cows at stalls 1, 4, 8)
```

---

## Intuition

**Binary search on the answer**: search over candidate values of "the minimum distance to enforce between cows." As that required distance increases, fewer cows can fit into the stalls (monotonically) — that monotonicity is what makes binary search valid. For each candidate distance, greedily check whether all `k` cows can be placed while respecting it: place a cow in the first stall, then keep placing the *next* cow in the first stall that's at least `minDist` away from the last placed one. This greedy strategy is optimal because placing a cow as early as possible can only ever leave **more** room for the remaining cows, never less — there's no benefit to delaying a placement.

---

## Approach

**`aggressiveCows(arr, k)`:**

1. Sort `arr` (stall positions) — needed for the greedy placement check to make sense.
2. Binary search range: `low = 1` (minimum meaningful distance) to `high = arr[n-1] - arr[0]` (the largest possible distance, spanning the whole stall range).
3. For each candidate `mid`: if `isPossible(arr, k, mid)` (all `k` cows fit with at least `mid` distance apart), record `ans = mid` and try for something even **bigger** (`low = mid + 1`) — since the goal is to *maximize* the minimum distance. Otherwise, `mid` is too large a requirement — try smaller (`high = mid - 1`).
4. Return `ans`.

**`isPossible(arr, k, minDist)`:**

1. Place the first cow at `arr[0]`, `cows = 1`.
2. Walk the remaining sorted stalls: whenever a stall is at least `minDist` away from the last-placed cow (`prevStall`), place a cow there too.
3. Return `true` as soon as `cows` reaches `k`; if the scan finishes without reaching `k`, return `false`.

---

## Code

```cpp
class Solution {
  public:
    // Binary search on the ANSWER (candidate minimum distance between cows): as the required
    // minimum distance increases, fewer cows can be placed (monotonically) — that's what makes
    // searching for the largest feasible distance valid. Maximizing the minimum separation is the
    // "aggressive" part: cows would fight if placed too close together, so spread them as far
    // apart as possible while still fitting all k of them.
    int aggressiveCows(vector<int> &arr, int k) {
        //sort the distance array
        sort(arr.begin(), arr.end());
        int n = arr.size();
        int low = 1, high = arr[n - 1] - arr[0], ans = -1;

        while(low <= high) {
            int mid = low + (high - low)/2;

            if(isPossible(arr, k, mid)) {
                ans = mid;
                low = mid + 1; //try for a bigger distance
            } else {
                high = mid - 1; //too far apart to fit k cows; try a smaller distance
            }
        }

        return ans;
    }

    // Greedily checks whether k cows can all be placed with at least minDist between every
    // consecutive pair: always place the next cow in the first stall that's far enough from the
    // last placed cow — greedy is optimal here because placing a cow as early as possible only
    // ever leaves MORE room for the remaining cows, never less.
    bool isPossible(vector<int> &arr, int k, int minDist) {
        int cows = 1; //place first cow at arr[0];
        int prevStall = arr[0];

        for(int i = 1; i < arr.size(); i++) {
            if(arr[i] - prevStall >= minDist) {
                //place the cow in this stall
                cows++;
                prevStall = arr[i];
            }
            if(cows >= k)
                return true;
        }

        return false;
    }
};
```

---

## Example

Consider `arr = [1, 2, 4, 8, 9]`, `k = 3` (sorted, already):

```text
low=1, high=8

mid=4: isPossible? cows=1,prev=1. stall2: 2-1=1<4 no. stall4: 4-1=3<4 no. stall8: 8-1=7>=4 -> cows=2,prev=8.
       stall9: 9-8=1<4 no. cows never reached 3 -> false -> high=3

mid=2: isPossible? cows=1,prev=1. stall2: 1<2 no. stall4: 4-1=3>=2 -> cows=2,prev=4.
       stall8: 8-4=4>=2 -> cows=3 -> true! -> ans=2, low=3

mid=3: isPossible? cows=1,prev=1. stall2: 1<3 no. stall4: 3>=3 -> cows=2,prev=4.
       stall8: 4>=3 -> cows=3 -> true! -> ans=3, low=4

low=4 > high=3 -> loop ends
```

`aggressiveCows` returns **3** — place cows at stalls `1`, `4`, `8`.

---

## Complexity

- **Time:** `O(n log(maxDist))` — binary search over the distance range, each iteration doing an `O(n)` greedy feasibility check.
- **Space:** `O(1)` extra (in-place sort).

---

## Pattern to Remember

```text
sort(arr)
low=1, high=arr[n-1]-arr[0]
binary search:
  isPossible(mid): greedily place cows, each at the first stall >= mid away from the last
  feasible: ans=mid; low=mid+1   (try for a bigger distance)
  infeasible: high=mid-1
return ans
```

### Key Idea

> **"Maximize the minimum gap" is the mirror image of "minimize the maximum load" (as in Book Allocation / Painter's Partition) — both are binary-search-on-the-answer problems built on a monotonic feasibility check, just searching in opposite directions: here, larger candidate values become HARDER to satisfy, so a feasible mid pushes the search up instead of down.**
