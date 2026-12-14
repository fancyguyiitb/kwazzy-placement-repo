# Remove Invalid Parentheses

## 1. Problem

Given a string `s` containing parentheses and letters, remove the **minimum number of invalid parentheses** so that the resulting string becomes valid.

Return **all unique valid strings** that can be obtained using the minimum number of removals.

Example:

```text
Input:  "()())()"

Output:
["(())()", "()()()"]
```

The order of the answers does not matter.

---

# 2. Intuition

A natural backtracking idea is:

> For every parenthesis, either **keep it** or **remove it**.

For example:

```text
        '('
       /   \
    KEEP   REMOVE
```

However, blindly exploring every possibility gives roughly `O(2^n)` states and can become too slow.

We can improve this by first determining:

> **Exactly how many `(` and `)` must be removed.**

Then our recursion only considers removing those necessary parentheses.

---

# 3. Finding the Minimum Number of Removals

We calculate:

```cpp
leftRemove
rightRemove
```

### `leftRemove`

Number of unmatched opening parentheses `(`.

### `rightRemove`

Number of unmatched closing parentheses `)`.

Scan the string:

```text
For '(':
    leftRemove++

For ')':
    if leftRemove > 0:
        match it with an opening bracket
        leftRemove--
    else:
        this ')' has no matching '('
        rightRemove++
```

For example:

```text
s = "())("
```

Process:

```text
( → leftRemove = 1
) → match it → leftRemove = 0
) → no '(' available → rightRemove = 1
( → leftRemove = 1
```

Therefore:

```text
leftRemove  = 1
rightRemove = 1
```

So at least **2 removals** are necessary.

---

# 4. Backtracking State

Our recursive function can be:

```cpp
solve(s, idx, leftRemove, rightRemove, balance, curr, ans)
```

### Parameters

| Parameter | Meaning |
|---|---|
| `s` | Original string |
| `idx` | Current character |
| `leftRemove` | Number of `(` still allowed/required to remove |
| `rightRemove` | Number of `)` still allowed/required to remove |
| `balance` | Current number of unmatched `(` in `curr` |
| `curr` | String constructed so far |
| `ans` | Set of unique valid answers |

---

# 5. What Does `balance` Mean?

`balance` tells us how many unmatched opening parentheses currently exist.

```text
'(' → balance++
')' → balance--
```

But there is an important rule:

```text
balance can NEVER become negative
```

Because that would mean we have encountered more closing parentheses than opening ones.

For example:

```text
")("
```

At the first character:

```text
balance = -1
```

Therefore this path can immediately be discarded.

This is a very useful pruning condition.

---

# 6. Decisions During Recursion

For every character:

## Case 1: Letter

Letters don't affect parenthesis validity.

So we have only one choice:

```cpp
curr.push_back(s[idx]);
solve(...);
curr.pop_back();
```

---

## Case 2: Opening Parenthesis `(`

We have two possibilities.

### Remove it

Only if we still have an opening parenthesis that needs to be removed:

```cpp
if(leftRemove > 0)
    solve(..., leftRemove - 1, ...);
```

### Keep it

Add it to the current string:

```cpp
curr.push_back('(');

solve(..., balance + 1, ...);

curr.pop_back();
```

---

# 7. Closing Parenthesis `)`

Again, two possibilities.

### Remove it

Only if we still need to remove an unmatched closing parenthesis:

```cpp
if(rightRemove > 0)
    solve(..., rightRemove - 1, ...);
```

### Keep it

We can only keep it if there is an opening parenthesis available to match it:

```cpp
if(balance > 0)
```

Then:

```cpp
curr.push_back(')');

solve(..., balance - 1, ...);

curr.pop_back();
```

This prevents invalid prefixes from ever being explored.

---

# 8. Base Case

When:

```cpp
idx == s.size()
```

we have processed the entire string.

A valid answer must satisfy:

```text
leftRemove == 0
rightRemove == 0
balance == 0
```

If all three are satisfied:

```cpp
ans.insert(curr);
```

We use a `set` to automatically eliminate duplicate strings.

---

# 9. Why We Don't Need `isValid()`

In the naive solution, we would generate a string and then call:

```cpp
isValid(curr)
```

But the optimized recursion already maintains:

```cpp
balance
```

and never allows:

```text
balance < 0
```

At the end we also require:

```text
balance == 0
```

Therefore every string inserted into `ans` is already guaranteed to be valid.

This avoids repeatedly scanning the entire generated string.

---

# 10. Complete Code

```cpp
class Solution {
public:
    vector<string> removeInvalidParentheses(string s) {

        int leftRemove = 0;
        int rightRemove = 0;

        // Find how many '(' and ')' must be removed.
        for(char ch : s) {

            if(ch == '(') {
                leftRemove++;
            }
            else if(ch == ')') {

                if(leftRemove > 0) {
                    // Match this ')' with an existing '('.
                    leftRemove--;
                }
                else {
                    // No '(' available to match this ')'.
                    rightRemove++;
                }
            }
        }

        unordered_set<string> ans;
        string curr;

        solve(
            s,
            0,
            leftRemove,
            rightRemove,
            0,
            curr,
            ans
        );

        return vector<string>(ans.begin(), ans.end());
    }

    void solve(
        string &s,
        int idx,
        int leftRemove,
        int rightRemove,
        int balance,
        string &curr,
        unordered_set<string> &ans
    ) {

        // Invalid prefix.
        if(balance < 0)
            return;

        // Processed the entire string.
        if(idx == s.size()) {

            // All required removals must have been performed
            // and all parentheses must be balanced.
            if(leftRemove == 0 &&
               rightRemove == 0 &&
               balance == 0) {

                ans.insert(curr);
            }

            return;
        }

        char ch = s[idx];

        // ------------------------------------------------
        // CASE 1: Opening parenthesis
        // ------------------------------------------------
        if(ch == '(') {

            // Choice 1: REMOVE this '('
            if(leftRemove > 0) {

                solve(
                    s,
                    idx + 1,
                    leftRemove - 1,
                    rightRemove,
                    balance,
                    curr,
                    ans
                );
            }

            // Choice 2: KEEP this '('
            curr.push_back('(');

            solve(
                s,
                idx + 1,
                leftRemove,
                rightRemove,
                balance + 1,
                curr,
                ans
            );

            // Backtrack
            curr.pop_back();
        }

        // ------------------------------------------------
        // CASE 2: Closing parenthesis
        // ------------------------------------------------
        else if(ch == ')') {

            // Choice 1: REMOVE this ')'
            if(rightRemove > 0) {

                solve(
                    s,
                    idx + 1,
                    leftRemove,
                    rightRemove - 1,
                    balance,
                    curr,
                    ans
                );
            }

            // Choice 2: KEEP this ')'
            // Only possible if there is an unmatched '('.
            if(balance > 0) {

                curr.push_back(')');

                solve(
                    s,
                    idx + 1,
                    leftRemove,
                    rightRemove,
                    balance - 1,
                    curr,
                    ans
                );

                // Backtrack
                curr.pop_back();
            }
        }

        // ------------------------------------------------
        // CASE 3: Letter
        // ------------------------------------------------
        else {

            // Letters cannot affect parenthesis validity,
            // so always keep them.
            curr.push_back(ch);

            solve(
                s,
                idx + 1,
                leftRemove,
                rightRemove,
                balance,
                curr,
                ans
            );

            // Backtrack
            curr.pop_back();
        }
    }
};
```

---

# 11. Example

Consider:

```text
s = "()())()"
```

First calculate the required removals.

Scanning:

```text
( → left = 1
) → left = 0
( → left = 1
) → left = 0
) → right = 1
( → left = 1
) → left = 0
```

So:

```text
leftRemove  = 0
rightRemove = 1
```

Therefore exactly **one `)` must be removed**.

The recursion explores the possible positions where that required `)` can be removed while ensuring that the remaining string never has a negative balance.

Eventually we obtain:

```text
(())()
()()()
```

Both require exactly one removal, so both are stored.

---

# 12. Why `balance` Is So Useful

Suppose we are constructing:

```text
"())"
```

The balance changes:

```text
( → 1
) → 0
) → -1
```

As soon as:

```cpp
balance < 0
```

we know this entire branch can never become valid.

Why?

Because adding more characters later cannot fix the fact that this prefix already contains too many `)`.

Therefore:

```cpp
if(balance < 0)
    return;
```

is an important pruning condition.

---

# 13. Handling Duplicate Answers

Suppose the string contains:

```text
"(())"
```

There can be multiple recursion paths that make the same resulting string, especially when identical parentheses occur.

Using:

```cpp
unordered_set<string> ans;
```

ensures that the final answers are unique.

At the end:

```cpp
return vector<string>(ans.begin(), ans.end());
```

converts the set into the required return type.

---

# 14. Backtracking Pattern

The general pattern is:

```text
                    current character
                    /              \
                 REMOVE           KEEP
                   |                |
             update removal      add to curr
                   |                |
                recurse           recurse
                                    |
                                backtrack
                                    |
                              remove from curr
```

The key idea is:

```text
Choose
   ↓
Explore
   ↓
Undo
```

---

# 15. Complexity

The problem is still exponential in the worst case because there can be many valid answers.

However, this optimized approach is significantly better than blindly generating every subsequence because:

- We know exactly how many `(` must be removed.
- We know exactly how many `)` must be removed.
- We never allow `balance < 0`.
- Letters don't create unnecessary branches.
- Duplicate results are eliminated.

The worst-case complexity is still exponential, but the pruning makes it much more practical.

Space complexity is approximately:

```text
O(n)
```

for the recursion/current string, excluding the space required to store the output.

---

# 16. Interview Takeaway

The important progression for this problem is:

### Naive idea

```text
For every parenthesis:
    keep / remove
    ↓
Generate all strings
    ↓
Check validity
```

Problem:

```text
Too many strings
```

### Better idea

First determine:

```text
minimum '(' removals
minimum ')' removals
```

Then:

```text
Backtracking
+
exact removal counts
+
balance tracking
+
pruning
+
set for uniqueness
```

The most important state is:

```cpp
(idx, leftRemove, rightRemove, balance)
```

and the most important pruning rule is:

```cpp
if(balance < 0)
    return;
```

This is the optimized backtracking pattern to remember for **Remove Invalid Parentheses**.