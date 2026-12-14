# First Negative Integer in Every Window of Size K

For every contiguous window of size `k` in an array, finds the first negative integer in that window (or `0` if the window has none), using a queue of indices in a single sliding-window pass.

## Class: `Solution`

| Member | Description |
|---|---|
| `vector<int> firstNegInt(vector<int>& arr, int k)` | Slides a window of size `k` across `arr`, maintaining a queue of the indices of negative numbers currently inside the window, and reads the queue's front for each window's answer. |

## How it works

1. Maintain a queue `q` holding the **indices** (not values) of negative numbers seen so far that could still be inside the current window.
2. Iterate `i` from `0` to `arr.size()-1`:
   - If `arr[i]` is negative, push its index `i` onto `q`.
   - Once the window is fully formed (`i >= k-1`, i.e. at least `k` elements have been scanned):
     - Drop the front of `q` if it now points outside the window — i.e. its index is `<= i-k`, meaning it belongs to the window that just slid past.
     - If `q` is non-empty, its front index is the leftmost (first-occurring) negative number still inside the window — append `arr[q.front()]` to the answer.
     - Otherwise the current window has no negative numbers — append `0`.
3. Return the answer vector, which has one entry per window (`arr.size() - k + 1` entries total).

Because indices are pushed in increasing order and popped only from the front when they age out, `q` always holds the negative indices inside the window in left-to-right order — so the front is always the *first* negative in the window, found without rescanning the window from scratch each time.

## Complexity

- Time: O(N) — each index is pushed and popped from `q` at most once
- Space: O(K) worst case for `q` (a window that's all negative numbers), plus O(N) for the output
