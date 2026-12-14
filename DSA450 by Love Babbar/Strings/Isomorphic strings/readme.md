# Isomorphic Strings

## Problem

Given two strings `s1` and `s2`, determine whether they're **isomorphic** — there exists a one-to-one, onto (bijective) mapping from every character in `s1` to a character in `s2`, consistent across all occurrences, such that replacing each character of `s1` per that mapping produces `s2`.

Examples:

```text
s1 = "egg", s2 = "add" → true    (e->a, g->d)
s1 = "foo", s2 = "bar" → false   (o would need to map to both 'a' and 'r')
s1 = "ab",  s2 = "aa"  → false   (both 'a' and 'b' would map to 'a' — not a valid bijection)
```

---

## Intuition

A single hash map from `s1` characters to `s2` characters only checks **one direction** — it would happily allow two *different* `s1` characters (like `'a'` and `'b'`) to both map to the *same* `s2` character (`'a'`), which is a many-to-one mapping, not a true bijection. To catch that, a **second** map in the reverse direction (`s2 -> s1`) is needed: if some `s2` character is already claimed by a different `s1` character than the current one, that's exactly the violation the forward-only map would miss.

---

## Approach

1. If `s1` and `s2` have different lengths, they can't be isomorphic — return `false`.
2. Two hash maps: `mp1` (`s1` char → `s2` char) and `mp2` (`s2` char → `s1` char).
3. For each position `i`, let `ch1 = s1[i]`, `ch2 = s2[i]`:
   - **Forward check**: if `ch1` is already in `mp1`, its mapped value must equal `ch2` (consistency) — otherwise return `false`. If it's not yet in `mp1`, record `mp1[ch1] = ch2`.
   - **Reverse check**: symmetrically, if `ch2` is already in `mp2`, its mapped value must equal `ch1` — otherwise return `false`. If not yet in `mp2`, record `mp2[ch2] = ch1`.
4. If every position passes both checks, the strings are isomorphic — return `true`.

---

## Code

```cpp
class Solution {
  public:
    // Isomorphic means a BIJECTIVE (one-to-one AND onto) character mapping — checking only
    // s1->s2 would allow two different s1 characters to both map to the same s2 character (a
    // many-to-one mapping, which isn't a valid bijection). Tracking the reverse mapping s2->s1
    // too is what catches that case and enforces a true one-to-one correspondence in both directions.
    bool areIsomorphic(string &s1, string &s2) {
        if (s1.length() != s2.length()) {
            return false;
        }

        int n = s1.length();
        unordered_map<char, char> mp1, mp2; //two maps to check for mapping in both directions

        for(int i = 0; i < n; i++) {
            char ch1 = s1[i];
            char ch2 = s2[i];

            //check s1 -> s2 mapping
            if (mp1.find(ch1) != mp1.end()) {
                if (mp1[ch1] != ch2) {
                    return false;
                }
            } else {
                mp1[ch1] = ch2;
            }

            //check s2 -> s1 mapping
            if(mp2.find(ch2) != mp2.end()) {
                if(mp2[ch2] != ch1)
                    return false;
            }
            else {
                mp2[ch2] = ch1;
            }
        }
        return true;
    }
};
```

---

## Example

Consider `s1 = "ab"`, `s2 = "aa"` (expected: `false` — `'a'` and `'b'` can't both map to `'a'`):

```text
i=0: ch1='a', ch2='a'
  mp1 doesn't have 'a' -> mp1['a']='a'
  mp2 doesn't have 'a' -> mp2['a']='a'

i=1: ch1='b', ch2='a'
  mp1 doesn't have 'b' -> mp1['b']='a'
  mp2 HAS 'a' -> mp2['a']='a', but ch1 is now 'b' != 'a' -> return false
```

`areIsomorphic("ab", "aa")` returns **false** — caught by the reverse-direction check, which the forward-only map alone would have missed (it would have happily recorded `mp1['b']='a'` and returned `true`).

---

## Complexity

- **Time:** `O(n)` — single pass, `O(1)` average hash map operations per character.
- **Space:** `O(1)` — bounded by the alphabet size (at most 256 entries per map for standard ASCII).

---

## Pattern to Remember

```text
mp1: s1_char -> s2_char, mp2: s2_char -> s1_char
for each position i:
  if s1[i] in mp1 and mp1[s1[i]] != s2[i]: false
  if s2[i] in mp2 and mp2[s2[i]] != s1[i]: false
  record both mappings if new
```

### Key Idea

> **"Bijective" is a two-directional guarantee — checking only the forward mapping verifies "well-defined" (each input maps to exactly one output) but not "injective" (no two inputs collide on the same output); the reverse map is what closes that gap.**
