# Smallest Number With At Least N Trailing Zeroes in Factorial

## Problem

Given an integer `n`, find the **smallest** non-negative integer `x` such that `x!` (factorial of `x`) has **at least `n`** trailing zeroes.

Examples:

```text
n = 1 → 5    (5! = 120, one trailing zero)
n = 0 → 0    (0! = 1, zero trailing zeroes, and 0 is the smallest valid answer)
```

---

## Intuition

Trailing zeroes in `x!` come from factors of `10 = 2 × 5`. Since factors of `2` are far more plentiful than factors of `5` among `1..x`, the trailing zero count is limited entirely by how many times `5` divides into `x!` — that's **Legendre's formula**: `floor(x/5) + floor(x/25) + floor(x/125) + ...` (the extra terms account for numbers like `25`, `125`, etc. that contribute more than one factor of `5`).

Crucially, `countZeros(x)` is **monotonically non-decreasing** in `x` — increasing `x` can never reduce its trailing zero count. That monotonicity is exactly what makes **binary search on the answer** valid: search over candidate values of `x` directly, converging on the smallest one whose zero count meets the target.

---

## Approach

**`findNum(n)`:**

1. Binary search over `x` in `[0, 5n]`. The upper bound `5n` is a safe, guaranteed-sufficient bound: `countZeros(5n) >= (5n)/5 = n` always holds (even before accounting for the higher powers of 5), so the true answer never exceeds `5n`.
2. For each candidate `mid`: if `countZeros(mid) >= n`, this `mid` is a valid candidate — record it as the current best `ans`, then search the **left** half (`high = mid - 1`) to see if something even smaller also works.
3. Otherwise, `mid` doesn't have enough trailing zeroes — search the **right** half (`low = mid + 1`).
4. Return `ans`, the smallest `x` found with `countZeros(x) >= n`.

**`countZeros(x)`:** computes `floor(x/5) + floor(x/25) + floor(x/125) + ...` without a separate loop per power of 5 — repeatedly dividing `x` by `5` and accumulating the running quotient naturally produces exactly this sum (each division step effectively "moves to the next power of 5").

---

## Code

```cpp
class Solution {
  public:
    // Binary search on the ANSWER (candidate value of x), exploiting that countZeros(x) is
    // monotonically non-decreasing in x — larger x can only have >= as many trailing zeros in x!.
    // Upper bound 5*n is safe: every 5th number contributes at least one factor of 5, so x=5n is
    // guaranteed to already have at least n trailing zeros (countZeros(5n) >= 5n/5 = n).
    int findNum(int n) {
        //we need atleast n factors of 5 to make this work
        int low = 0, high = 5 * n, ans = 0;
        
        while(low <= high) {
            int mid = low + (high - low)/2;
            
            if(countZeros(mid) >= n) {
                ans = mid;
                //search in left sub-half as we need smallest
                high = mid - 1;
            }
            
            else
                low = mid + 1; //search in right sub-half 
        }
        
        return ans;
    }
    // Counts trailing zeros in x! via Legendre's formula: the number of trailing zeros equals the
    // number of times 5 divides into x! as a factor, which is floor(x/5) + floor(x/25) + floor(x/125)
    // + ... (each successive term counts numbers contributing an EXTRA factor of 5, e.g. 25
    // contributes two 5s, not just one). Repeatedly dividing x by 5 and accumulating computes
    // exactly this sum without needing a separate loop per power of 5.
    int countZeros(int x) {
        int count = 0;
        while(x) {
            x = x/5;
            count += x;
        }
        return count;
    }
};
```

---

## Example

Consider `n = 3` (expected answer `15`, since `15! = 1307674368000` has 3 trailing zeroes, and `14!` has only 2):

```text
low=0, high=15

mid=7: countZeros(7): 7/5=1, count=1; 1/5=0, stop -> count=1. 1>=3? no -> low=8
mid=(8+15)/2=11: countZeros(11): 11/5=2,count=2; 2/5=0,stop -> count=2. 2>=3? no -> low=12
mid=(12+15)/2=13: countZeros(13): 13/5=2,count=2; stop -> count=2. 2>=3? no -> low=14
mid=(14+15)/2=14: countZeros(14): 14/5=2,count=2; stop -> count=2. 2>=3? no -> low=15
mid=15: countZeros(15): 15/5=3,count=3; 3/5=0,stop -> count=3. 3>=3? yes -> ans=15, high=14

low(15) > high(14) -> loop ends
```

`findNum(3)` returns **15**.

---

## Complexity

- **Time:** `O(log(n) · log(n))` — binary search does `O(log(5n))` iterations, each calling `countZeros`, which itself runs in `O(log_5(x))` (repeated division by 5).
- **Space:** `O(1)`.

---

## Pattern to Remember

```text
countZeros(x) = floor(x/5) + floor(x/25) + floor(x/125) + ...   (Legendre's formula, via repeated /5)
binary search x in [0, 5n] for the smallest x with countZeros(x) >= n
```

### Key Idea

> **When a target quantity (trailing zeros) is a monotonic function of a candidate value (x), "find the smallest x achieving at least this target" is always a binary-search-on-the-answer problem — the search space doesn't need to be a sorted array, just a range over which the check function is monotonic.**
