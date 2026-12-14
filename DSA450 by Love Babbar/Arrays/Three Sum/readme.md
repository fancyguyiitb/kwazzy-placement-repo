# Three Sum

## Problem

Given an array `nums` and a `target`, find all **unique triplets** `[nums[i], nums[j], nums[k]]` (distinct indices) whose sum equals `target`.

Examples:

```text
nums = [-1, 0, 1, 2, -1, -4], target = 0 → [[-1,-1,2], [-1,0,1]]
```

---

## Intuition

Brute force is `O(n^3)`. Sorting first enables a much faster approach: fix the smallest element of the triplet at index `i`, then use **two pointers** (`j` starting just after `i`, `k` at the end) to find pairs summing to `target - nums[i]` — the same technique as [Two Sum on a sorted array](../), just nested inside a loop over `i`. Sorting also makes **duplicate skipping** simple: equal values become adjacent, so a run of duplicates can be skipped by just comparing neighbors.

---

## Approach

1. **Sort `nums`** — enables both the two-pointer search and easy duplicate detection.
2. Loop `i` from `0` to `n-3` (inclusive — `j` and `k` need at least 2 more elements after `i`; if `n < 3` this loop never runs and the result is empty):
   - **Skip duplicate `i`**: if `nums[i] == nums[i-1]`, this value was already fully explored as a previous `i` — `continue` to avoid duplicate triplets.
   - Set `j = i+1`, `k = n-1`.
   - While `j < k`:
     - `sum = nums[i] + nums[j] + nums[k]`.
     - **`sum == target`**: found a triplet — push it. Then skip forward past any run of duplicate values at `j` (`nums[j] == nums[j+1]`) and skip backward past any run of duplicate values at `k` (`nums[k] == nums[k-1]`) — note `k` moves *downward*, so its duplicate check must compare against the element *behind* it (`k-1`), mirroring how `j`'s forward-moving check compares against the element *ahead* of it (`j+1`). Finally, advance `j++` and `k--` once more to move past the triplet just used.
     - **`sum < target`**: the pair is too small — advance `j++` (increasing the sum).
     - **`sum > target`**: the pair is too big — decrement `k--` (decreasing the sum).
3. Return `ans`.

---

## Code

```cpp
class Solution {
    public:
        vector<vector<int>> threeSum(vector<int>& nums, int target) {
            //sort the array first
            sort(nums.begin(), nums.end());
            vector<vector<int>> ans;

            int n = nums.size();

            // i only needs to go up to n-3 (inclusive) since j and k need at least 2 more elements
            // after it; if n < 3 the loop condition is immediately false and ans stays empty
            for(int i=0; i <= n-3; i++) {
                //skip duplicates in i: since nums is sorted, any run of equal values at index i
                //would explore the exact same (j, k) search space as the previous i, producing
                //duplicate triplets
                if(i != 0 && nums[i] == nums[i-1]) 
                    continue;

                int j = i+1, k = n-1;

                while(j < k) {
                    int sum = nums[i] + nums[j] + nums[k];

                    if(sum == target) {
                        ans.push_back({nums[i], nums[j], nums[k]});

                        //skip duplicates in j and k
                        while(j < k && nums[j] == nums[j+1])
                            j++;
                        // k moves DOWNWARD, so its duplicate-run check must compare against the
                        // element BEHIND it (nums[k-1]), not ahead (nums[k+1]) — the original
                        // nums[k+1] check compares against the wrong neighbor (and is also an
                        // out-of-bounds read whenever k is still at n-1, i.e. a match found on the
                        // very first check of this i's while-loop, since nums[n] doesn't exist)
                        while(j < k && nums[k] == nums[k - 1])
                            k--;

                        //increment j and decrement k after pushing the triplet
                        j++;
                        k--;
                    }

                    else if(sum < target) {
                        j++;
                    }
                    else {
                        k--;
                    }
                }
            }
            return ans;
        }
};
```

---

## Example

Consider `nums = [-4, -1, -1, 0, 1, 2]` (already sorted), `target = 0`:

```text
i=0 (nums[0]=-4): j=1,k=5
  sum=-4+(-1)+2=-3 < 0 -> j++
  sum=-4+(-1)+2=-3 < 0 (j=2, nums[2]=-1) -> j++
  sum=-4+0+2=-2 < 0 -> j++
  sum=-4+1+2=-1 < 0 -> j++ (j=5==k, loop ends)

i=1 (nums[1]=-1): j=2,k=5
  sum=-1+(-1)+2=0 == target -> push [-1,-1,2]
    skip j-dup: nums[2]=-1, nums[3]=0 -> no dup
    skip k-dup: nums[5]=2, nums[4]=1 -> no dup
    j++, k-- -> j=3,k=4
  sum=-1+0+1=0 == target -> push [-1,0,1]
    no dups either side
    j++, k-- -> j=4,k=3 -> loop ends (j<k false)

i=2 (nums[2]=-1): nums[2]==nums[1] -> skip (duplicate i)

i=3 (nums[3]=0): j=4,k=5
  sum=0+1+2=3 > 0 -> k--  (k=4==j, loop ends)
```

`threeSum` returns **`[[-1,-1,2], [-1,0,1]]`**.

---

## Complexity

- **Time:** `O(n^2)` — `O(n)` outer loop over `i`, each with an `O(n)` two-pointer sweep; sorting is `O(n log n)`, dominated by the `O(n^2)` search.
- **Space:** `O(1)` extra (excluding the output and the sort's internal space).

---

## Pattern to Remember

```text
sort nums
for i in [0, n-3]:
  skip if nums[i] == nums[i-1]
  j, k = i+1, n-1
  while j < k:
    sum = nums[i]+nums[j]+nums[k]
    sum == target: record triplet; skip j-duplicates forward (nums[j+1]),
                    skip k-duplicates backward (nums[k-1]); then j++, k--
    sum <  target: j++
    sum >  target: k--
```

### Key Idea

> **Sorting turns "find a pair summing to X" into a two-pointer sweep, and turns duplicate detection into a simple adjacent-neighbor check — but the direction of that check must always match the direction the pointer is moving (forward neighbor for a forward-moving pointer, backward neighbor for a backward-moving one), or it silently checks the wrong thing.**
