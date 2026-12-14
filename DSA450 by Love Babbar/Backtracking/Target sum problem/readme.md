# Target Sum / Combination Sum

## Problem

Given an array of distinct positive integers and a target sum, find all unique combinations (an element may be used an **unlimited** number of times) that sum to the target.

Example:

```text
arr = [2, 3, 6, 7], target = 7
→ [[2, 2, 3], [7]]
```

---

## Intuition

Backtracking with **unbounded repetition** of each element: at every step, decide whether to include the current element (and since it can be reused, stay at the same index for the next decision) or move permanently past it. This differs from the usual "pick or skip, always advance" backtracking template in exactly one place — the "take" branch recurses with the *same* index, not `idx + 1` — which is what allows an element to appear multiple times in one combination.

---

## Approach

**`solve(idx, path, target, arr, ans)`**:

1. If `target == 0`, the running `path` sums to exactly the target — record it as a valid combination.
2. If `target < 0` (overshot) or `idx` has run off the end of the array, dead end — return.
3. **Take** `arr[idx]`: push it onto `path`, recurse with the *same* `idx` and `target - arr[idx]` (since the element can be reused), then pop it back off (backtrack).
4. **Don't take** `arr[idx]`: recurse with `idx + 1`, `target` unchanged — permanently skip this element going forward.

**`targetSumComb(arr, target)`** kicks off `solve(0, {}, target, arr, {})`.

---

## Bug found and fixed

**`solve` was defined nested inside `targetSumComb`'s body** — and after its `return ans;` statement, making it doubly broken. C++ doesn't support nested function definitions at all, so this is a straight compile error. Confirmed via g++: `"a function-definition is not allowed here"`, plus a second error (`"'solve' was not declared in this scope"`) from the call to `solve` *above* the nested definition, since that definition wasn't even in scope yet.

**Fix:** moved `solve` out to be its own sibling member function of `Solution`, declared alongside `targetSumComb` rather than nested inside it.

**Verified correct** after the fix via the classic reference example (`arr=[2,3,6,7], target=7`): produces exactly `[[2,2,3], [7]]`, matching the standard expected output for this problem.

---

## Code

```cpp
class Solution {
  public:
    // BUG FIX: `solve` was defined NESTED INSIDE `targetSumComb`'s body, after its `return ans;`
    // — C++ doesn't support nested function definitions, so this was a straight compile error
    // ("a function-definition is not allowed here", confirmed via g++), and the `solve(...)` call
    // above it couldn't even resolve ("'solve' was not declared in this scope") since the nested
    // definition wasn't in scope yet either. Fixed by moving `solve` out to be its own sibling
    // member function of the class, declared after `targetSumComb` like any other helper.
    vector<vector<int>> targetSumComb(vector<int> &arr, int target) {
        vector<vector<int>> ans;
        vector<int> path;
        solve(0, path, target, arr, ans);
        return ans;
    }

    // Backtracking with UNBOUNDED repetition: an element can be reused any number of times in
    // the same combination, so the "take current element" branch recurses with the SAME `idx`
    // (not idx+1) — only the "don't take it" branch advances to idx+1, permanently moving past
    // this element once skipped.
    void solve(int idx, vector<int> &path, int target, vector<int> &arr, vector<vector<int>> &ans) {
        //first check if the target is 0, if yes then we have found a valid combination
        if(target == 0) {
            ans.push_back(path);
            return;
        }

        //if the target is less than 0 or we have reached the end of the array, then return
        if(target < 0 || idx >= arr.size())
            return;

        //take current element, we can take the same element again, so we don't increment the index
        path.push_back(arr[idx]);
        solve(idx, path, target - arr[idx], arr, ans);
        path.pop_back();

        //don't take current element, move to the next index
        solve(idx + 1, path, target, arr, ans);
    }
};
```

---

## Example

Consider `arr = [2, 3, 6, 7]`, `target = 7`:

```text
solve(0, [], 7):
  take 2: solve(0, [2], 5):
    take 2: solve(0, [2,2], 3):
      take 2: solve(0, [2,2,2], 1):
        take 2: solve(0, [2,2,2,2], -1): target<0 -> return
        pop; don't take 2: solve(1, [2,2,2], 1):
          take 3: target 1-3=-2 -> return; pop
          don't take 3: solve(2, [2,2,2], 1):
            take 6: -5 -> return; pop
            don't take: solve(3, [2,2,2], 1):
              take 7: -6 -> return; pop
              don't take: solve(4, ...): idx>=size -> return
      pop; don't take 2: solve(1, [2,2], 3):
        take 3: solve(1, [2,2,3], 0): target==0 -> ans += [2,2,3] !
        pop; don't take 3: solve(2, [2,2], 3): (eventually exhausts, no more valid combos here)
    pop; don't take 2: solve(1, [2], 5): (eventually exhausts without reaching 0 via remaining elements combined with a single 2)
  pop; don't take 2: solve(1, [], 7):
    take 3: solve(1, [3], 4): ... (exhausts without success)
    don't take 3: solve(2, [], 7):
      take 6: solve(2, [6], 1): ... (exhausts)
      don't take 6: solve(3, [], 7):
        take 7: solve(3, [7], 0): target==0 -> ans += [7] !
        don't take 7: solve(4, [], 7): idx>=size -> return
```

Final result: **`[[2, 2, 3], [7]]`**.

---

## Complexity

- **Time:** Exponential in the worst case (`O(2^target)`-ish, bounded by how many ways elements can combine), typical for unbounded-choice backtracking.
- **Space:** `O(target / minElement)` recursion depth in the worst case, plus `O(total output size)` for `ans`.

---

## Pattern to Remember

```text
solve(idx, path, target):
  if target == 0: ans.push(path); return
  if target < 0 or idx >= n: return
  path.push(arr[idx])
  solve(idx, path, target - arr[idx])   // SAME idx — element can repeat
  path.pop()
  solve(idx + 1, path, target)          // advance idx — permanently skip this element
```

### Key Idea

> **"Each element may be reused unlimited times" in a combination-backtracking problem is implemented by NOT advancing the index in the "take" branch — only the "skip" branch moves forward, which is the single-line difference between this and the more common "each element used at most once" template.**
