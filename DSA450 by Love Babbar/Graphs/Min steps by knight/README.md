# Minimum Steps by Knight

Given a chessboard of size `n×n` and a knight's starting and target squares (1-indexed), finds the minimum number of knight moves needed to go from start to target, using BFS over the implicit graph where each square is a node and each legal knight move is an edge — each queued state carries its own move count directly.

## Class: `Solution`

| Member | Description |
|---|---|
| `int minStepToReachTarget(vector<int>& knightPos, vector<int>& targetPos, int n)` | Converts both positions to 0-indexed, then BFS's outward from the start square, with each queue entry storing `{{row, col}, moves}`, returning `moves` the instant the target square is dequeued, or `-1` if unreachable. |
| `void solveDfs(int row, int col, int targetRow, int targetCol, int n, vector<vector<int>> &visited, int moves, int &ans)` | An alternative DFS-based exploration that tracks the best (`min`) move count found across all paths to the target. Not called from `minStepToReachTarget` — see Note. |
| `bool isSafe(int row, int col, int n, vector<vector<int>> &visited)` | Bounds-checks a candidate square and confirms it hasn't been visited yet. |

## Intuition

Every knight move has the same "cost" (one move), so this is exactly the unweighted shortest-path setting where BFS is guaranteed to find the optimal answer — the first time any square is reached, it's necessarily via the fewest possible moves, for the same reason BFS works for any unweighted shortest-path problem (see the [BFS traversal](../Theory/BFS%20algo/README.md) and [unweighted shortest path](../Theory/Shortest%20path%20in%20directed%20or%20undirected%20unweighted%20graph/README.md) write-ups). The file's own comment calls this out directly: DFS can find *a* path, but has no mechanism to guarantee it finds the *shortest* one.

Rather than processing the queue in batches of "one full level at a time" (tracking a shared `moves` counter incremented once per level), this version bakes the move count directly into each queue entry — `{{row, col}, moves}` — so a dequeued node already knows its own distance from the start, without needing any level-boundary bookkeeping. Both approaches compute the same answer; this one trades a slightly larger per-node payload for simpler loop structure.

The 8 knight-move offsets (`dx`/`dy` pairs) enumerate every one of the knight's characteristic "L-shaped" moves: 2 squares in one direction and 1 square perpendicular, in all 8 orientations.

## How it works (as intended)

1. Convert `knightPos`/`targetPos` from 1-indexed to 0-indexed coordinates.
2. Seed a queue with `{{startRow, startCol}, 0}` and mark the start square visited.
3. While the queue isn't empty: dequeue `{{row, col}, moves}`.
   - If `(row, col)` is the target, return `moves` immediately — it was reached in exactly this many moves.
   - Otherwise, try all 8 knight-move offsets; for each resulting square that's on the board and unvisited (`isSafe`), mark it visited and enqueue `{{newRow, newCol}, moves + 1}`.
4. If the queue empties without finding the target, it's unreachable — return `-1`.

## Dry run

`knightPos = [1,1]`, `targetPos = [4,4]`, `n = 8` → 0-indexed: start `(0,0)`, target `(3,3)`

| Dequeued `{(row,col), moves}` | Target? | Newly enqueued (each with `moves+1`) |
|---|---|---|
| `{(0,0), 0}` | no | `(2,1)`, `(1,2)` — the only 2 of 8 offsets that land on-board |
| `{(2,1), 1}` | no | `(0,2)`, `(4,0)`, `(4,2)`, `(1,3)`, `(3,3)` |
| `{(1,2), 1}` | no | `(3,1)`, `(0,4)`, `(2,0)`, `(2,4)` (its move to `(3,3)` is skipped — already visited) |
| `{(0,2), 2}` | no | — |
| `{(4,0), 2}` | no | — |
| `{(4,2), 2}` | no | — |
| `{(1,3), 2}` | no | — |
| `{(3,3), 2}` | **yes** | return `2` |

So `minStepToReachTarget([1,1], [4,4], 8) = 2` — reachable via e.g. `(0,0) → (2,1) → (3,3)`, matching the same result the level-batched approach would give (the two formulations differ only in bookkeeping style, not in what they compute).

## Complexity

- Time: O(n²) — each of the `n²` board squares is enqueued and processed at most once, with O(1) (8 offsets) work per square
- Space: O(n²) for `visited` and the queue

## Note

This file does **not compile**: `queue<pair<int, int>> q;` is declared on [min_steps_by_knight.cpp:11](min_steps_by_knight.cpp#L11), and a second, differently-typed variable also named `q` — `queue<pair<pair<int, int>, int>> q;` — is declared on [min_steps_by_knight.cpp:17](min_steps_by_knight.cpp#L17), in the same function scope. Redeclaring a variable with the same name in the same scope is a compile error in C++. The first `q` (and the `visited[startRow][startCol] = 1;` on line 13 that uses it) is dead — everything that follows uses the second, correctly-typed `q`; the fix is simply to delete lines 11 and 13 (the stray first declaration and its redundant visited-marking, both superseded by lines 17–21).

Separately, `solveDfs` is dead code from `minStepToReachTarget`'s perspective — it's never called by the entry point, only `isSafe` is shared between the two approaches. It also has a latent bug if it *were* used: `visited[row][col] = 1` is set on entry but never reset to `0` before returning (no backtracking un-mark), so once any path uses a square, no other path can ever pass through it again — this can cause `solveDfs` to miss valid (possibly shorter) paths that revisit a square via a different route.
