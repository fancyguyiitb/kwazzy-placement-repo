# Check Survival on an Island

## Problem

Given `S` days to survive, needing `M` units of food per day, with the ability to buy at most `N` units of food on any day **except Sundays** (food bought can be stockpiled for later), find the minimum number of shopping trips needed to survive all `S` days — or `-1` if it's impossible within those `S` days. Day 1 is assumed to be a Monday, so Sundays fall on days `7, 14, 21, ...`.

Example:

```text
S = 10, N = 16, M = 2
→ total food needed = 20, buying days available = 9 (10 days minus 1 Sunday)
→ minimum shopping trips = ceil(20/16) = 2  (2 <= 9, so survival is possible in 2 trips)
```

---

## Intuition

Since food can be stockpiled, the exact *timing* of purchases doesn't matter — only two numbers matter: the **total food needed** over `S` days (`S * M`), and the **total food buyable per shopping trip** (`N`). The minimum number of shopping trips required is just `ceil(totalFood / N)`. Survival is possible exactly when that many trips can actually be scheduled within the number of non-Sunday days available in `S` days.

---

## Approach

1. `sundays = S / 7` — Sundays fall every 7th day starting from day 7.
2. `buyingDays = S - sundays` — every other day is a valid shopping day.
3. `totalFood = S * M` — total food required across all `S` days.
4. `ans = ceil(totalFood / N)` — minimum number of shopping trips needed to accumulate that much food, buying at most `N` per trip.
5. If `ans <= buyingDays`, survival is possible in exactly `ans` trips; otherwise, there aren't enough shopping days available, so return `-1`.

---

## Bug found and fixed

**`ans` was used without ever being declared** — a straight compile error (`'ans' was not declared in this scope; did you mean 'abs'?`, confirmed via g++, on all three lines that referenced it).

**Fix:** added `int ans;` before its first use.

The underlying formula itself was already correct — **re-verified** via two independently hand-computed examples: `(S=10, N=16, M=2)` → `2` (matches the classic reference example), and an impossible case `(S=10, N=3, M=3)` → `-1` (needs `10` shopping trips but only `9` are available).

---

## Code

```cpp
class Solution {
  public:
    // Can she survive S days, needing M food/day, when she can buy at most N food on any
    // non-Sunday day (food can be stockpiled in advance, so only the TOTAL amount buyable across
    // all available days matters, not the day-by-day order)? Day 1 is assumed to be a Monday, so
    // Sundays fall on day 7, 14, 21, ... -> S/7 of them within S days.
    int minimumDays(int S, int N, int M) {

        int sundays = S / 7;
        int buyingDays = S - sundays; // Total days we can buy food in S days
        int totalFood = S * M; // Total food we need in S days

        // BUG FIX: `ans` was used without ever being declared — a compile error ("'ans' was not
        // declared in this scope"). Declaring it here.
        int ans;
        if(totalFood % N == 0) 
            ans =  totalFood / N; // If total food required is divisible by food we can buy every day, we can survive in (S * M) / N days

        else 
            ans = totalFood / N + 1; // If total food required is not divisible by food we can buy every day, we can survive in (S * M) / N + 1 days

        // `ans` is the minimum number of BUYING days needed to accumulate enough total food;
        // if that fits within the number of buying days actually available in S days, survival
        // is possible using exactly that many shopping trips (she just needs to buy FULLY on
        // `ans` of the available days — order/timing doesn't matter since food is stockpiled).
        if(ans <= buyingDays) // If we can survive in buying days, return ans
            return ans;

        else // If we can't survive in buying days, return -1
            return -1;
    }
};
```

---

## Example

Consider `S = 10, N = 16, M = 2`:

```text
sundays = 10/7 = 1
buyingDays = 10 - 1 = 9
totalFood = 10 * 2 = 20

20 % 16 != 0 -> ans = 20/16 + 1 = 1 + 1 = 2

ans (2) <= buyingDays (9) -> return 2
```

`minimumDays(10, 16, 2)` returns **2**.

Now an impossible case, `S = 10, N = 3, M = 3`:

```text
sundays = 1, buyingDays = 9
totalFood = 10 * 3 = 30

30 % 3 == 0 -> ans = 30/3 = 10

ans (10) <= buyingDays (9)? no -> return -1
```

`minimumDays(10, 3, 3)` returns **-1**.

---

## Complexity

- **Time:** `O(1)` — purely arithmetic, no loops.
- **Space:** `O(1)`.

---

## Pattern to Remember

```text
minimumDays(S, N, M):
  sundays = S / 7
  buyingDays = S - sundays
  totalFood = S * M
  ans = ceil(totalFood / N)
  return (ans <= buyingDays) ? ans : -1
```

### Key Idea

> **When a resource can be stockpiled in advance, a scheduling problem often collapses to pure arithmetic — "can enough total capacity fit within the available number of opportunities" — with no need to simulate day-by-day order at all, since timing is irrelevant once the total is all that matters.**
