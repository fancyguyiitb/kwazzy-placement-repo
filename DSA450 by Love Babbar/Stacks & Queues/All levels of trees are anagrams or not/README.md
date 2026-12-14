# All Levels of Trees Are Anagrams or Not

Checks whether two binary trees have, at every depth level, the same multiset of node values (i.e. each level's values are anagrams of each other), using simultaneous level-order (BFS) traversal of both trees.

## Class: `Solution`

| Member | Description |
|---|---|
| `bool areAnagrams(Node* root1, Node* root2)` | Runs BFS on both trees in lockstep, one level at a time, comparing the frequency of values at each level. |

## How it works

1. Push `root1` into queue `q1` and `root2` into queue `q2`.
2. While both queues are non-empty, process one level at a time:
   - If the two queues don't hold the same number of nodes (`size1 != size2`), the levels can't possibly be anagrams of each other — return `false` immediately.
   - Otherwise, pop exactly `size1` nodes from each queue in parallel. For each pair `(n1, n2)`, increment a shared frequency map on `n1->data` and decrement it on `n2->data` — this tallies "how much more of this value tree 1 has than tree 2" per value, for just this level. Push each node's non-null children into its own queue for the next level.
   - After the whole level has been consumed, scan the frequency map: if any value's count isn't exactly `0`, the two levels don't contain the same multiset of values — return `false`.
3. If both queues run out of nodes together without any level failing the check, every level was a match — return `true`.

## Complexity

- Time: O(N) — every node in both trees is visited once
- Space: O(W) — the queues and per-level frequency map hold at most the widest level's worth of nodes, `W`

## Note

The file as written has several typos that would need fixing before it compiles:
- [tree_level_anagrams.cpp:15](tree_level_anagrams.cpp#L15) — `quue<Node*> q1, q2;` should be `queue<Node*> q1, q2;`.
- [tree_level_anagrams.cpp:19](tree_level_anagrams.cpp#L19) — `!q1.empty && !q2.empty()` is missing parentheses on the first call; should be `!q1.empty() && !q2.empty()`.
- [tree_level_anagrams.cpp:28](tree_level_anagrams.cpp#L28) — `Ndoe* n1 = q1.front();` should be `Node* n1 = q1.front();`.
