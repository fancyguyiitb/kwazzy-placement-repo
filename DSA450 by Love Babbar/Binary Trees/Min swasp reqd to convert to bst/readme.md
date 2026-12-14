# Minimum Swaps Required to Convert a Binary Tree to a BST

## Problem

Given the **level-order traversal** of a binary tree (as an array), find the minimum number of swaps required so that its **inorder traversal** becomes sorted — i.e. so the tree becomes a valid BST.

Example:

```text
arr (level order) = [5, 6, 7, 8, 9, 10, 11]
→ min swaps = 3
```

---

## Intuition

A tree is a valid BST exactly when its **inorder traversal is sorted**. Swapping two *values* in the level-order array corresponds directly to swapping those two nodes in the tree — so this reduces to a pure array problem: "what's the minimum number of swaps to sort this array?" This is the same classic problem as [Min swaps to sort array](../../Searching%20%26%20Sorting/Min%20swaps%20to%20sort%20array/readme.md), just applied here to a tree's level-order values instead of a plain array.

The standard technique: pair each value with its original index, sort by value, then repeatedly swap each out-of-place element directly into its correct slot (cycle sort). Every swap permanently fixes at least one element, so the total count equals the sum over every permutation cycle of `(cycle length - 1)`.

---

## Approach

1. Build `sorted`, a vector of `{value, originalIndex}` pairs from `arr`.
2. Sort `sorted` by value — now `sorted[i].second` tells you which original index the value that *should* sit at position `i` came from.
3. Walk `i` from `0` to `n-1`:
   - If `sorted[i].second != i`, the value currently at `sorted[i]` belongs somewhere else. Swap `sorted[i]` with `sorted[sorted[i].second]` (the slot it actually belongs in), increment `count`, and **retry the same `i`** (via `--i`, since whatever just got swapped *into* position `i` might also need moving).
   - If `sorted[i].second == i`, this position is already correct — move on.
4. Return `count`.

---

## Code

```cpp
class Solution {
  public:
    // `arr` is the level-order traversal of a binary tree; a BST's INORDER traversal must be
    // sorted, so this reduces to: "minimum adjacent-swap-free swaps to sort this array" (same
    // problem as the classic "Minimum swaps to sort an array", applied here to the level-order
    // values — swapping any two array elements corresponds to swapping those two nodes in the tree).
    int minSwaps(vector<int>& arr) {
        //sort the array: since inorder of bst is sorted, we can find the number of swaps required to sort the array
        vector<pair<int, int>> sorted;
        for(int i=0; i<arr.size(); i++) {
            sorted.push_back({arr[i], i});
        }
        
        sort(sorted.begin(), sorted.end());
        
        int count = 0;
        
        // Cycle-sort approach: at each position i, `sorted[i].second` is the ORIGINAL index that
        // value belongs at (post-sort). If it's not already i, swap it directly into its correct
        // slot (sorted[sorted[i].second]) and recheck the same position i (via --i, since whatever
        // just got swapped INTO position i might also be out of place). Each swap places at least
        // one more element permanently, so the total swap count equals sum over all cycles of
        // (cycle length - 1) — the standard minimum-swaps-to-sort result.
        for(int i=0; i < arr.size(); i++) {
            //check if current is where it shoudl be, else, swap
            if(sorted[i].second != i) {
                swap(sorted[i], sorted[sorted[i].second]);
                count++;
                --i;
            }
        }
        
        return count;
    }
};
```

---

## Example

Consider `arr = [3, 1, 2]`:

```text
sorted (value, originalIndex), before sort: [(3,0), (1,1), (2,2)]
after sorting by value:                     [(1,1), (2,2), (3,0)]

i=0: sorted[0]=(1,1), second=1 != 0
     swap sorted[0] and sorted[1] -> [(2,2), (1,1), (3,0)]
     count=1, retry i=0

i=0: sorted[0]=(2,2), second=2 != 0
     swap sorted[0] and sorted[2] -> [(3,0), (1,1), (2,2)]
     count=2, retry i=0

i=0: sorted[0]=(3,0), second=0 == 0 -> move on
i=1: sorted[1]=(1,1), second=1 == 1 -> move on
i=2: sorted[2]=(2,2), second=2 == 2 -> move on
```

Final `count = 2`. This matches the manual cycle decomposition of the permutation `[3,1,2] -> [1,2,3]`: value `3` (at index 0) needs to go to index 2, value `2` (at index 2) needs to go to index 1, value `1` (at index 1) needs to go to index 0 — one 3-cycle `(0 -> 2 -> 1 -> 0)`, requiring `3 - 1 = 2` swaps.

---

## Complexity

- **Time:** `O(n log n)` — dominated by the initial sort; the cycle-sort pass itself is `O(n)` (each element is swapped into place at most once).
- **Space:** `O(n)` for the `sorted` vector of pairs.

---

## Pattern to Remember

```text
minSwaps(arr):
  sorted = [(arr[i], i) for i in range(n)], sorted by value
  count = 0
  for i in 0..n-1:
    while sorted[i].second != i:
      swap(sorted[i], sorted[sorted[i].second])
      count++
  return count
```

### Key Idea

> **"Minimum swaps to sort an array" always equals the sum of `(cycle length - 1)` over every cycle in the permutation that maps current positions to sorted positions — the swap-into-place-and-retry loop here is simply tracing out those cycles one at a time without needing to detect or enumerate them explicitly.**
