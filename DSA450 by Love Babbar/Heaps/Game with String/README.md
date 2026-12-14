# Game with String

Given a string `s` and an integer `k`, choose any `k` characters (with repetition allowed across different distinct letters) to remove one at a time, and for the remaining frequency of each distinct character compute `sum(freq^2)`; find the arrangement of those `k` removals that **minimizes** this sum, using a max-heap greedy approach.

## Class: `Solution`

| Member | Description |
|---|---|
| `int minValue(string &s, int k)` | Counts character frequencies, then greedily decrements the currently-largest frequency `k` times using a max-heap, and returns the sum of squares of the final frequencies. |

## Intuition

The sum of squares `Σ freq(c)²` is minimized when the frequencies are as *evenly spread out* as possible, and maximized when they're as *lopsided* as possible — this falls out of the fact that for a fixed total count, squaring penalizes large values disproportionately (e.g. `5² + 1² = 26` vs `3² + 3² = 18` for the same total of 6). So to minimize the sum with only `k` decrements available, each decrement should always be spent on whichever character currently has the **highest** frequency — chipping away at the tallest peak first is what keeps the distribution as flat as possible.

A max-heap is exactly the right tool for "repeatedly find and update the current maximum": pop the largest frequency, decrement it, and push it back (unless it hits 0, in which case that letter drops out of consideration entirely). Repeating this `k` times greedily flattens the frequency distribution as much as `k` allows, which is what minimizes the final sum of squares.

## How it works

1. Build a frequency map `freq` counting occurrences of each character in `s`.
2. Push every frequency value into a max-heap `maxHeap` (order across distinct characters doesn't matter, only the multiset of frequency values).
3. Repeat up to `k` times (stopping early if the heap empties): pop the current largest frequency, decrement it by 1, and push it back only if it's still positive (a frequency that hits 0 means that character has been fully "used up" and no longer contributes to the sum).
4. Once all `k` decrements are spent (or the heap is empty), drain the heap and accumulate `freq²` for every remaining frequency into `sum`.
5. Return `sum`.

## Dry run

`s = "aabbccc"`, `k = 3`

Frequencies: `a:2, b:2, c:3` → max-heap initially (as a multiset): `{3, 2, 2}`

| Iteration | Pop | Decrement to | Push back? | Heap after |
|---|---|---|---|---|
| 1 (k=3) | 3 | 2 | yes (>0) | `{2, 2, 2}` |
| 2 (k=2) | 2 | 1 | yes (>0) | `{2, 1, 2}` → `{2, 2, 1}` |
| 3 (k=1) | 2 | 1 | yes (>0) | `{2, 1, 1}` |

Loop ends (`k` exhausted). Remaining frequencies: `{2, 1, 1}` → `sum = 2² + 1² + 1² = 4 + 1 + 1 = 6`.

(For comparison, spending the 3 decrements unevenly — e.g. all 3 on the same letter, turning `3,2,2` into `0,2,2` — would give `0² + 2² + 2² = 8`, confirming the greedy "always hit the current max" choice gives the smaller sum.)

## Complexity

- Time: O(N + D log D + k log D), where `N = s.size()` and `D` = number of distinct characters (frequency counting is O(N); each heap push/pop is O(log D), done O(D) times to build the heap and up to `k` times in the greedy loop)
- Space: O(D) for the frequency map and heap

## Note

The file as written won't compile as-is:
- `pripority_queue<int> maxHeap;` (line 10) — misspelled `priority_queue`.
- Line 12 pushes into `pq`, and lines 15–17/27–29 read from `pq` and `pa`, but the declared variable is `maxHeap`; `pq`/`pa` are never declared. These should all consistently refer to the same max-heap variable.
- Line 15's loop condition `!pa.empty() && k--` decrements `k` even on iterations where the heap is already empty and the `&&` short-circuits before reaching `k--` — this particular short-circuit ordering is actually fine (it only decrements when the heap check passed), but relies on `k--` being placed after `&&` intentionally to avoid over-decrementing past an empty heap.
