# Number of Distinct Combinations to Reach a Score

## Problem

Given a target score `n`, count the number of **distinct combinations** of `3`, `5`, and `10` point plays that add up to exactly `n`. Order doesn't matter — `3+5` and `5+3` are the same combination.

Examples:

```text
n = 8  → 1   (3 + 5)
n = 10 → 2   (10, or 5 + 5)
```

---

## Intuition

This is the classic **unbounded knapsack "count combinations"** pattern: each denomination (`3`, `5`, `10`) can be used **any number of times**, and the order of use doesn't matter. To avoid counting the same combination multiple times (e.g. both `3+5` and `5+3`), the recursion processes denominations **left to right and never goes back** — once a denomination is skipped (moved past), it's never revisited. This naturally produces unordered combinations instead of ordered arrangements.

---

## Approach

**`countWays(n)`:** sets up `coins = {3, 5, 10}` and kicks off the recursion from `idx = 0` with the full target `n` remaining.

**`solveRec(idx, coins, remaining)`:**

1. Base case: `remaining < 0` (overshot the target on some earlier pick) or `idx >= coins.size()` (ran out of denominations to try) → `0`, this path can't work.
2. Base case: `remaining == 0` → `1`, this path exactly hit the target — a valid combination. (This check always fires before `idx` could run out of bounds for the same state, since `remaining` only ever reaches `0` via the `incl` branch below, which keeps `idx` unchanged and already valid.)
3. `incl`: if `coins[idx]` still fits (`remaining - coins[idx] >= 0`), recurse **with the same `idx`** on the reduced remainder — this is what makes the coin "unbounded": it can be picked again and again.
4. `excl`: recurse with `idx + 1` and the same `remaining` — move on to the next denomination, never using `coins[idx]` again from this point forward.
5. Return `incl + excl`.

---

## Code

```cpp
class Solution {
  public:
    int countWays(int n) {
        //  coutn ways to make score n using 3, 5 and 10 points. This is a classic unbounded knapsack problem where we can take any number of coins of each denomination.
        // counts UNORDERED combinations (e.g. 3+5 and 5+3 are the same combination), not permutations,
        // because coins are only ever considered from left to right (idx never decreases)
        vector<int> coins = {3, 5, 10};
        return solveRec(0, coins, n);
    }

    int solveRec(int idx, vector<int> &coins, int remaining) {
        // out of coin denominations to try, or overshot the target — this path can't reach 0 exactly
        if(remaining < 0 || idx >= coins.size())
            return 0;

        // exactly hit the target score — this is one valid combination. This check always fires
        // before idx can run out of bounds for the same state, since remaining only ever reaches 0
        // via the `incl` branch below (which keeps idx unchanged and already-valid), never via `excl`.
        if(remaining == 0)
            return 1;

        // include: reuse coins[idx] again (unbounded — idx stays the same, so this coin can be
        // picked any number of times)
        int incl = 0;
        if(remaining - coins[idx] >= 0)
            incl = solveRec(idx, coins, remaining - coins[idx]);
        // exclude: move on to the next denomination, never using coins[idx] again
        int excl = solveRec(idx + 1, coins, remaining);
        return incl + excl;
    }
};
```

---

## Example

Consider `n = 8`, `coins = {3, 5, 10}` (expected answer: `1`, from `3 + 5`):

```text
solveRec(0, coins, 8):
  incl: 8-3=5 >= 0 → solveRec(0, coins, 5)
    incl: 5-3=2 >= 0 → solveRec(0, coins, 2)
      incl: 2-3<0 → 0
      excl: solveRec(1, coins, 2)
        incl: 2-5<0 → 0
        excl: solveRec(2, coins, 2)
          incl: 2-10<0 → 0
          excl: solveRec(3, coins, 2) → idx>=3 → 0
          returns 0
        returns 0
      returns 0
    incl(idx=0,rem=5) = 0
    excl: solveRec(1, coins, 5)
      incl: 5-5=0 >= 0 → solveRec(1, coins, 0) → remaining==0 → 1
      excl: solveRec(2, coins, 5)
        incl: 5-10<0 → 0
        excl: solveRec(3, coins, 5) → idx>=3 → 0
        returns 0
      returns 1 + 0 = 1
    solveRec(0, coins, 5) = incl(0) + excl(1) = 1
  incl(idx=0, rem=8) = 1
  excl: solveRec(1, coins, 8)
    incl: 8-5=3 >= 0 → solveRec(1, coins, 3) → (no combination of {5,10} sums to 3) → 0
    excl: solveRec(2, coins, 8) → (no combination of {10} sums to 8) → 0
    returns 0
  excl(idx=0, rem=8) = 0

solveRec(0, coins, 8) = incl(1) + excl(0) = 1
```

`countWays(8)` returns **1** — the only combination is `3 + 5`.

---

## Complexity

- **Time:** `O(n / min(coins))` per branch in the worst case, exponential overall without memoization — this file only implements the brute-force recursion (`solveRec`); adding memoization on `(idx, remaining)` would bring it down to `O(len(coins) * n)`.
- **Space:** `O(n / min(coins))` recursion depth in the worst case.

---

## Pattern to Remember

```text
solveRec(idx, remaining):
  remaining < 0 or idx == len(coins) → 0     (dead end)
  remaining == 0                     → 1     (found one combination)
  incl (same idx, reuse this coin)   → solveRec(idx, remaining - coins[idx])
  excl (next idx, never use this coin again) → solveRec(idx + 1, remaining)
  return incl + excl
```

### Key Idea

> **"Unordered combinations with repetition allowed" comes from combining two DP ideas: the `incl` branch stays on the same `idx` to allow unlimited reuse of a denomination (unbounded knapsack), while the `excl` branch strictly advances `idx` and never returns to it, which is exactly what prevents `3+5` and `5+3` from being counted as two different combinations.**
