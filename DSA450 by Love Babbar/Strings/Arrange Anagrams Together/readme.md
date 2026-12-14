# Arrange Anagrams Together

## Problem

Given an array of strings `arr`, group all anagrams together. Each group should appear in the output in the order its **first member first occurred** in `arr`.

Examples:

```text
arr = ["god", "dog", "act", "cat", "tac"]
→ [["god", "dog"], ["act", "cat", "tac"]]
```

---

## Intuition

Two strings are anagrams of each other exactly when their characters, sorted, produce the same string — so **sorting each string gives a canonical "key"** shared by every member of its anagram group. Grouping by that key is a straightforward hash-map job. The subtlety is **output order**: the groups must come out in the order their first member appeared in the input, which requires explicitly tracking first-occurrence order — a plain `std::map` does *not* do this, since it iterates in **key order** (lexicographic), not insertion order.

---

## Approach

1. For each string `str` in `arr`, compute its sorted form `key`.
2. If `key` hasn't been seen before, record it in a separate `order` list (capturing the position of its *first* occurrence).
3. Append `str` to `mp[key]`, the running group of original strings sharing that key.
4. After processing every string, build the final answer by iterating `order` (not `mp` directly) — this guarantees groups come out in first-occurrence order, since `order` was built in exactly that sequence.

### The bug this avoids

The original version used `std::map<string, vector<string>>` with a comment claiming it "preserves the order of insertion." That's incorrect: `std::map` is a sorted associative container — it iterates in **key order**, not insertion order. For `arr = ["god","dog","act","cat","tac"]`, `"god"` is the first string encountered, but its key `"dgo"` sorts *after* `"act"`'s key `"act"` alphabetically — so a `std::map`-based version would wrongly output the `"act"` group before the `"god"`/`"dog"` group. This was confirmed by compiling and running both versions side by side:

```text
OLD (std::map, key order):        act cat tac | god dog |
NEW (unordered_map + order list): god dog | act cat tac |
```

The fix uses an `unordered_map` (no ordering guarantees, but `O(1)` average lookups) for the actual grouping, plus a separate `order` vector that explicitly records first-occurrence order — then iterates `order`, not the map, when building the final result.

---

## Code

```cpp
class Solution {
  public:
    // Groups should appear in the order their first member first occurred in `arr`. NOTE: std::map
    // does NOT preserve insertion order — it iterates in KEY order (lexicographic on the sorted
    // anagram-key), which is a different thing. e.g. for arr=["god","dog","act","cat","tac"], "god"
    // occurs first, but its key "dgo" sorts AFTER "act"'s key "act" alphabetically, so a plain
    // std::map would wrongly emit the "act" group before the "god"/"dog" group. Fixed here by using
    // an unordered_map for O(1) grouping, plus a separate `order` list recording each key's first
    // occurrence to control the final iteration order.
    vector<vector<string>> anagrams(vector<string>& arr) {
        unordered_map<string, vector<string>> mp; //sorted string -> all original strings that are anagrams of it
        vector<string> order; //records each distinct key in the order it was FIRST seen

        for(string str : arr) {
            string key = str;
            sort(key.begin(), key.end()); //sort the string to get the key

            if(mp.find(key) == mp.end())
                order.push_back(key); //first time seeing this key: remember its position

            mp[key].push_back(str); //push the original string in the vector of that key
        }

        vector<vector<string>> ans;

        for(const string &key : order) {
            ans.push_back(mp[key]); //push the vector of anagrams, in first-occurrence order
        }

        return ans;
    }
};
```

---

## Example

Consider `arr = ["god", "dog", "act", "cat", "tac"]`:

```text
"god": key="dgo" -> new key -> order=["dgo"]; mp["dgo"]=["god"]
"dog": key="dgo" -> already seen; mp["dgo"]=["god","dog"]
"act": key="act" -> new key -> order=["dgo","act"]; mp["act"]=["act"]
"cat": key="act" -> already seen; mp["act"]=["act","cat"]
"tac": key="act" -> already seen; mp["act"]=["act","cat","tac"]

build ans by iterating order=["dgo","act"]:
  ans = [ mp["dgo"], mp["act"] ] = [ ["god","dog"], ["act","cat","tac"] ]
```

`anagrams` returns **`[["god","dog"], ["act","cat","tac"]]`** — groups in first-occurrence order.

---

## Complexity

- **Time:** `O(n * k log k)` where `k` is the max string length — sorting each string dominates; grouping itself is `O(n)` average with the hash map.
- **Space:** `O(n * k)` for the map and the output.

---

## Pattern to Remember

```text
for str in arr:
  key = sorted(str)
  if key is new: record it in an `order` list
  group[key].append(str)
return [group[key] for key in order]   // NOT for key in group — a sorted map reorders by key!
```

### Key Idea

> **"Preserves insertion order" is a claim about the *container*, not something to assume from a comment — `std::map` sorts by key, `std::unordered_map` gives no ordering guarantee at all, and neither preserves insertion order. When insertion order actually matters, track it explicitly with a separate list.**
