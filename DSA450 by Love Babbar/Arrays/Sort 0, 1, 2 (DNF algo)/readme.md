# Sort 0, 1, 2 (Dutch National Flag Algorithm)

## Problem

Given an array `arr` containing only `0`s, `1`s, and `2`s, sort it **in-place** in a single pass (no extra array, `O(1)` extra space).

Examples:

```text
arr = [2, 0, 2, 1, 1, 0] → [0, 0, 1, 1, 2, 2]
```

---

## Intuition

Since there are only 3 distinct values, the array can be partitioned into 4 regions using **3 pointers**: `low`, `mid`, `high`. The invariant maintained throughout is:

```text
[0, low)       all 0s     (finalized)
[low, mid)     all 1s     (finalized)
[mid, high]    unexplored (not yet looked at)
(high, n-1]    all 2s     (finalized)
```

`mid` is the "current element" pointer, scanning left to right. Depending on what `arr[mid]` is, it either gets swapped into the correct finalized region or the scan just moves forward — this is the classic **Dutch National Flag** partitioning scheme (originally devised by Dijkstra for a 3-way partition, mirroring the 3 stripes of the Dutch flag).

---

## Approach

Scan while `mid <= high`:

1. **`arr[mid] == 0`**: swap it with `arr[low]`. Since everything in `[low, mid)` is already known to be `1`, `arr[low]` is either already a `0` or (when `low == mid`) is `arr[mid]` itself — either way, this swap safely extends the `0`s region and pulls whatever was at `low` up to `mid` to be examined next. Advance **both** `low++` and `mid++` (the swapped-in value at `mid` is guaranteed to be `1` or was just handled, so it's safe to move past it too).
2. **`arr[mid] == 1`**: it's already exactly where it belongs (the boundary of the finalized-1s region). Just advance `mid++`.
3. **`arr[mid] == 2`**: swap it with `arr[high]`, shrinking the unexplored region from the right. `mid` does **not** advance here — the newly swapped-in element at `mid` (from the old `arr[high]`) hasn't been examined yet and could be `0`, `1`, or `2`, so it must be re-checked on the next iteration. Advance `high--`.

The loop terminates when `mid > high`, meaning the unexplored region is empty and the whole array is partitioned into the three finalized regions.

---

## Code

```cpp
class Solution {
  public:
    // Dutch National Flag algorithm: maintains 3 regions as invariants while scanning once —
    //   [0, low)       all 0s (finalized)
    //   [low, mid)     all 1s (finalized)
    //   [mid, high]    unexplored
    //   (high, n-1]    all 2s (finalized)
    void sort012(vector<int>& arr) {
        int n = arr.size();
        int low = 0, mid = 0, high = n-1;
        
        while(mid <= high) {
            if(arr[mid] == 0) {
                // arr[low] is either already 0 or (if low==mid) is arr[mid] itself, and everything
                // in [low, mid) is already known to be 1, so this swap is always safe: it moves the
                // 0 into the finalized-0s region and pulls a 1 (or itself) up to be re-examined
                swap(arr[low], arr[mid]); //swap the elements at low and mid indices
                low++; 
                mid++; //increment both low and mid pointers
            }
            
            else if(arr[mid] == 1) {
                // already in the correct region, just extend the finalized-1s zone
                mid++; //increment mid pointer only
            }
            
            else if(arr[mid] == 2) {
                // swap the 2 out to the finalized-2s region; mid does NOT advance here, because the
                // element swapped in from arr[high] hasn't been examined yet and could be 0, 1, or 2
                swap(arr[mid], arr[high]); //swap the elements at mid and high indices
                high--; //decrement high pointer only
            }
        }
    }
};
```

---

## Example

Consider `arr = [2, 0, 2, 1, 1, 0]` (`n = 6`):

```text
low=0, mid=0, high=5

mid=0: arr[0]=2 -> swap(arr[0],arr[5]) -> arr=[0,0,2,1,1,2], high=4
mid=0: arr[0]=0 -> swap(arr[0],arr[0]) (low==mid) -> low=1, mid=1
mid=1: arr[1]=0 -> swap(arr[1],arr[1]) -> low=2, mid=2
mid=2: arr[2]=2 -> swap(arr[2],arr[4]) -> arr=[0,0,1,1,2,2], high=3
mid=2: arr[2]=1 -> mid=3
mid=3: arr[3]=1 -> mid=4

mid(4) > high(3) -> loop ends
```

Final `arr = [0, 0, 1, 1, 2, 2]` — fully sorted.

---

## Complexity

- **Time:** `O(n)` — each element is examined a bounded number of times (`mid` always advances except on a `2`-swap, and `high` strictly decreases on every `2`-swap, so the total work is linear).
- **Space:** `O(1)` — sorted entirely in place with 3 index variables.

---

## Pattern to Remember

```text
low, mid, high = 0, 0, n-1
while mid <= high:
  arr[mid]==0: swap(low, mid); low++; mid++
  arr[mid]==1: mid++
  arr[mid]==2: swap(mid, high); high--   (mid does NOT advance — recheck the swapped-in value)
```

### Key Idea

> **Three pointers carve the array into 4 regions in a single left-to-right pass — the subtlety that makes it work is that a `2`-swap must NOT advance `mid`, since the value swapped in from the unexplored right side hasn't been classified yet, while a `0`-swap safely can, since the value swapped in from the already-classified left side is always a known `1`.**
