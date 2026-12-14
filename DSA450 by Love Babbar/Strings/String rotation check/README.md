# Check if Two Strings are Rotations of Each Other

Given two strings `s1` and `s2`, return whether `s2` can be obtained by **rotating** `s1`, i.e. by moving some prefix of `s1` to its end.
```
s1 = "abcd"  →  rotations: "abcd", "bcda", "cdab", "dabc"
```

## Class: `Solution`

| Member | Description |
|---|---|
| `bool areRotations(string &s1, string &s2)` | Returns `true` if the lengths match and `s2` appears inside `s1 + s1`. |

## Approach: the `s1 + s1` trick

Write `s1 = A + B`, where `A` is the prefix that gets moved. Its rotation is `B + A`. Now look at `s1` written twice:
```
s1 + s1 = A B A B
            └─┬─┘
            B + A     ← the rotation sits right in the middle
```
So **every rotation of `s1` is a substring of `s1 + s1`**. The converse holds too: any substring of `s1 + s1` with length `|s1|` starts at some offset `k` and reads `s1[k…] + s1[…k-1]`, which is a rotation.

That gives a two-step check:
1. `|s1| == |s2|`
2. `s2` is a substring of `s1 + s1`

**Both steps are needed.** Without the length check, any shorter substring also passes. For example, `"bc"` is inside `"abcdabcd"`, but it isn't a rotation of `"abcd"`.

## Dry run

**`s1 = "abcd"`, `s2 = "cdab"`**
```
lengths 4 == 4               ✓
doubled = "abcdabcd"
               ^^^^          "cdab" found at index 2   →  true
```

**`s1 = "abcd"`, `s2 = "acbd"`**
```
lengths 4 == 4               ✓
doubled = "abcdabcd"         "acbd" not found          →  false
```

**`s1 = "abcd"`, `s2 = "bc"`**
```
lengths 4 != 2               →  false  (without this check it would wrongly be true)
```

## Complexity
- **Time:** building `s1 + s1` is O(n). `string::find` is usually fast, but its worst case is O(n · m) on inputs like `"aaaa…ab"`. If you need a guaranteed O(n), use **KMP** (or the Z-algorithm) to search for `s2` in `s1 + s1`.
- **Space:** O(n) for the doubled string. (KMP adds O(n) for the LPS array.)

## Bug fixes (history)
The original version was:
```cpp
s1 += s1;
if(s1.find(s2) != string::npos) return true;
return false;
```
1. **It had no length check,** so `areRotations("abcd", "bc")` returned `true`.
2. **It changed the caller's string.** `s1` is passed by reference (`string &s1`), so `s1 += s1` permanently doubled the caller's string. Any later use of `s1` by the caller would see `"abcdabcd"`. The fixed version builds `s1 + s1` in a local variable instead.

## Test cases
| s1 | s2 | expected |
|---|---|---|
| `"abcd"` | `"cdab"` | `true` |
| `"abcd"` | `"abcd"` | `true` (rotation by 0) |
| `"abcd"` | `"acbd"` | `false` (same letters, not a rotation) |
| `"abcd"` | `"bc"` | `false` (shorter substring) |
| `"abc"` | `"abcd"` | `false` (different lengths) |
| `""` | `""` | `true` |

All of these pass (compiled with `-Wall`), and the caller's `s1` is still `"abcd"` after the call.
