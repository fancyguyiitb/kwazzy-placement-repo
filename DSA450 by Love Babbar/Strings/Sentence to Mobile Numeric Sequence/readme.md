# Sentence to Mobile Numeric Keypad Sequence

## Problem

Given a sentence `s` (uppercase letters and spaces), convert it into the numeric key sequence you'd type on an old T9-style mobile keypad, where pressing a key `n` times cycles through its letters.

```text
2: A B C     3: D E F     4: G H I
5: J K L     6: M N O     7: P Q R S
8: T U V     9: W X Y Z   0: (space)
```

Examples:

```text
s = "GFG" → "43334"   (G=4, F=333, G=4)
```

---

## Intuition

Each character maps to a fixed digit sequence — the digit for its key, repeated however many presses it takes to reach that letter (e.g. `C` is the 3rd letter on key `2`, so it's `"222"`). Build a lookup table once, then just concatenate the mapped sequence for every character in the sentence, in order.

---

## Approach

1. Build a hash map `keypad` from every character (`A`-`Z`, and space) to its exact keypad digit sequence, hardcoded per the standard T9 layout.
2. For each character `ch` in `s`, append `keypad[ch]` to the result string.
3. Return the concatenated result.

Note: this assumes `s` only contains characters present in the map (uppercase `A`-`Z` and spaces). Since `unordered_map::operator[]` never throws on a missing key — it silently inserts and returns a default-constructed value (an empty string, for `string`) — a lowercase letter or any other unmapped character would contribute **nothing** to the output rather than raising an error, which could be surprising if the input ever violates that assumption.

---

## Code

```cpp
class Solution {
  public:
    // Assumes s contains only uppercase letters and spaces (matching the keypad map's keys below);
    // a lowercase letter or any other unmapped character would silently look up a default-inserted
    // empty string (unordered_map::operator[] never fails, it just inserts "" for a missing key),
    // producing no digits for that character rather than an error.
    string printSequence(string &s) {
        // create a hashmap to store the mapping of characters to their corresponding mobile keypad numbers
        unordered_map<char, string> keypad = {
          {'A', "2"}, {'B', "22"}, {'C', "222"},
          {'D', "3"}, {'E', "33"}, {'F', "333"},
          {'G', "4"}, {'H', "44"}, {'I', "444"},
          {'J', "5"}, {'K', "55"}, {'L', "555"},
          {'M', "6"}, {'N', "66"}, {'O', "666"},
          {'P', "7"}, {'Q', "77"}, {'R', "777"}, {'S', "7777"},
          {'T', "8"}, {'U', "88"}, {'V', "888"},
          {'W', "9"}, {'X', "99"}, {'Y', "999"}, {'Z', "9999"},
          {' ', "0"}
        };
        string ans = "";
        for(char ch : s)
          ans += keypad[ch];
        return ans;
    }
};
```

---

## Example

Consider `s = "GFG"`:

```text
G -> "4"
F -> "333"
G -> "4"

concatenated: "4" + "333" + "4" = "43334"
```

`printSequence` returns **"43334"**.

---

## Complexity

- **Time:** `O(n)` — one hash map lookup and constant-size append per character (each mapped sequence is at most 4 digits long, a fixed bound).
- **Space:** `O(1)` for the fixed-size lookup table; `O(n)` for the output string.

---

## Pattern to Remember

```text
build char -> digit-sequence lookup table once
for each character in s: append its mapped sequence to the result
```

### Key Idea

> **When a transformation is a fixed, known mapping from input symbols to output sequences (like a keypad layout), just encode that mapping directly as a lookup table — there's no algorithmic cleverness needed beyond getting the table itself right.**
