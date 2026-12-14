# Friends Pairing Problem

## Problem
Given `n` friends, each friend can either remain single or be paired with exactly one other friend (pairing is mutual and non-transitive — no friend can be in more than one pair). Count the total number of distinct ways to group the `n` friends under these rules.

## Approach
State: `solve(n)` = number of ways to pair up (or leave single) `n` friends.

Base case: `n <= 2` → return `n` (`0` friends: `0`; `1` friend: only option is to stay single, `1` way; `2` friends: either both stay single, or the two pair with each other — `2` ways).

Transition, focusing on what happens to the `n`-th friend specifically:
- **Stay single**: the `n`-th friend remains unpaired, and the rest of the problem is exactly `solve(n-1)` — count all the ways to arrange the remaining `n-1` friends.
- **Pair up**: the `n`-th friend pairs with any one of the other `n-1` friends (`n-1` choices for a partner), and whichever friend is chosen is now "used up," leaving `n-2` friends still to be arranged — `solve(n-2)` ways for each of those `n-1` partner choices.

```
solve(n) = solve(n-1) + (n-1) * solve(n-2)
```

These two cases are mutually exclusive and collectively exhaustive (the `n`-th friend is either single or paired — no third option, and never both), so their counts simply add.

## Implementations (in order of optimization)
1. **`solveRec`** — Plain recursion directly on the recurrence above. Exponential time, since `solve(n-1)` and `solve(n-2)` overlap heavily across different branches (the classic Fibonacci-like recursion tree redundancy).
2. **`solveMem`** — Top-down memoization with `dp[n]`, `-1` sentinel for "not yet computed". This is the version `countFriendsPairings()` (the entry point) actually calls. O(n) time.

## Dry run

`countFriendsPairings(4)` — expected `f(4) = 10`

Building up from the base cases:

| `n` | Computation | Result |
|---|---|---|
| 1 | base case | 1 |
| 2 | base case | 2 |
| 3 | `solve(2) + 2·solve(1) = 2 + 2·1` | 4 |
| 4 | `solve(3) + 3·solve(2) = 4 + 3·2` | **10** |

`solveMem(4, dp)`: `n=4 > 2`, so compute `single = solveMem(3, dp)`. That call computes `single = solveMem(2, dp) = 2` (base case) and `paired = 2 * solveMem(1, dp) = 2 * 1 = 2`, giving `dp[3] = 4`. Back at `n=4`: `single = 4`, `paired = 3 * solveMem(2, dp) = 3 * 2 = 6` (note `solveMem(2, ...)` hits the base case again here rather than reading a memoized value, since `n <= 2` returns immediately without ever touching `dp` — harmless, since it's O(1) work either way). `dp[4] = 4 + 6 = 10`.

This reproduces the well-known sequence `f(1..5) = 1, 2, 4, 10, 26` — each term counting, for example, `f(3)=4`: {all 3 single}, {1-2 paired, 3 single}, {1-3 paired, 2 single}, {2-3 paired, 1 single}.

## Complexity
- Time: O(n) for `solveMem` (each `n` computed once, memoized), O(2ⁿ) worst case for `solveRec`
- Space: O(n) for `dp`, plus O(n) recursion stack depth

## Note
`solve(0)` returns `0` via the base case (`n <= 2` → return `n`). Depending on convention, `f(0)` is sometimes defined as `1` instead (an empty group has exactly one — the empty — arrangement), but since the recurrence never actually calls `solve(0)` in practice — `solve(2)` and below are always resolved directly by the base case, without recursing into `n-2 = 0` — this doesn't affect the correctness of any `countFriendsPairings(n)` call for `n >= 1`; it would only matter if `countFriendsPairings(0)` itself were called and `0` weren't the intended answer for that specific input.
