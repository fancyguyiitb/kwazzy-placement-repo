# Snakes and Ladders

## Problem

Given an `n x n` `board` where each cell holds `-1` (no snake/ladder) or the destination cell number of a snake/ladder starting there, find the **minimum number of dice rolls** (`1`–`6` each) to go from cell `1` to cell `n*n`, following any snake/ladder landed on. Return `-1` if it's not reachable.

Examples:

```text
board = [[-1,-1,-1,-1,-1,-1],
         [-1,-1,-1,-1,-1,-1],
         [-1,-1,-1,-1,-1,-1],
         [-1,35,-1,-1,13,-1],
         [-1,-1,-1,-1,-1,-1],
         [-1,15,-1,-1,-1,-1]]
→ 4
```

---

## Intuition

Every cell is a graph node, and from cell `curr` you can move to `curr+1 .. curr+6` (whichever is `≤ n*n`) — snakes/ladders just relabel where a move actually lands. **Minimum number of moves** in an unweighted graph (each dice roll costs exactly one "move," regardless of the die value) is exactly what **BFS** computes: explore level by level, and the level at which the target is first dequeued is the answer.

The main bookkeeping challenge is that the board is given as a 2D grid in **boustrophedon** (snake-like) order — row `n-1` (bottom) is cells `1..n`, row `n-2` is cells `n+1..2n` but read right-to-left, and so on, alternating direction each row. Converting to a flat 1D array first (`arr[1..n*n]`) makes the BFS itself simple integer arithmetic.

---

## Approach

**Step 1 — Flatten the board (`arr`):**

1. Start at the bottom row (`i = n-1`) and walk upward (`i` decreasing), since cell `1` is at the bottom-left.
2. Alternate direction each row: `leftToRight` starts `true` (row `n-1` read left→right into `arr[1..n]`), then flips every row (row `n-2` read right→left, etc.) — this mirrors how the numbers actually snake across the board.
3. `index` increments through `1..n*n` as cells are assigned.

**Step 2 — BFS from cell `1`:**

1. `visited[]` tracks cells already enqueued, `moves` counts BFS levels (dice rolls taken so far), `start = 1`, `end = n*n`.
2. Standard level-order BFS: process the queue **one full level at a time** (snapshot `size = q.size()` before the inner loop, since the queue grows during the loop as new cells get pushed) — every node processed within one level is reachable in exactly `moves` rolls.
3. For each `curr` dequeued: if it's `end`, we've found the destination in the minimum number of moves — return `moves` immediately.
4. Otherwise, try every dice value `1..6`: `next = curr + dice`. Skip if `next > end` (out of bounds — the target must be landed on exactly since a value `> n*n` isn't a normal Snake & Ladder rule here). If `arr[next] != -1`, `next` has a snake or ladder, so jump straight to its destination (never chain further snakes/ladders from there in the same step — that's why the raw `dice` result is what's looked up in `arr`, not `next` after already following one).
5. If `next` hasn't been visited, mark it visited and enqueue it.
6. After a full level is processed, increment `moves` for the next level.
7. If the queue empties without ever dequeuing `end`, return `-1` (unreachable).

---

## Code

```cpp
class Solution {
public:
    int snakesAndLadders(vector<vector<int>>& board) {
        int n = board.size();
        // store the values in a 1D array
        vector<int> arr(n * n + 1);
        bool leftToRight = true;
        int index = 1;
        // board is given like a normal 2D array; flatten it into boustrophedon order,
        // starting from the bottom row (cell 1) and alternating direction each row
        for (int i = n - 1; i >= 0; i--) {
            if (leftToRight) {
                for (int j = 0; j < n; j++) {
                    arr[index++] = board[i][j];
                }
            } else {
                for (int j = n - 1; j >= 0; j--) {
                    arr[index++] = board[i][j];
                }
            }
            leftToRight = !leftToRight;
        }

        // visited array to keep track of visited cells
        vector<bool> visited(n * n + 1, false);

        int moves = 0;
        int start = 1;
        int end = n * n;
        
        queue<int> q;
        q.push(start);
        visited[start] = true;

        // do bfs — each level of the BFS corresponds to one additional dice roll
        while(!q.empty()) {
            int size = q.size();
            // `size` here is the int snapshotted above, not a function call — use it directly.
            // Snapshotting matters because the queue grows mid-loop as neighbors get pushed;
            // without it, the loop bound would keep moving and blur BFS levels together.
            for(int i = 0; i < size; i++) {
                int curr = q.front();
                q.pop();

                if(curr == end) {
                    return moves;
                }

                // check all possible moves from the current cell
                for(int dice = 1; dice <= 6; dice++) {
                    int next = curr + dice;
                    // check for out of bounds
                    if(next > end) {
                        continue;
                    }
                    // check if the next cell has a snake or ladder, if it does, move to the destination
                    // cell, but dont follow the subsequent snakes or ladders (only one hop is applied)
                    if(arr[next] != -1) {
                        next = arr[next];
                    }
                    if(!visited[next]) {
                        visited[next] = true;
                        q.push(next);
                    }
                }
            }
            moves++;
        }

        return -1;
    }
};
```

---

## Example

Consider `n = 4` with `arr` (1-indexed, flattened) such that `arr[2] = 10` (ladder from `2` to `10`), all other cells `-1`, and `end = 16`:

```text
moves=0: q=[1], visited={1}

Level 0 (moves=0), process curr=1:
  dice=1: next=2, arr[2]=10 → next=10, unvisited → push 10, visited={1,10}
  dice=2: next=3, arr[3]=-1 → push 3, visited+={3}
  dice=3: next=4 → push 4
  dice=4: next=5 → push 5
  dice=5: next=6 → push 6
  dice=6: next=7 → push 7
moves++ → moves=1

Level 1 (moves=1), process curr=10,3,4,5,6,7 (size=6):
  from curr=10: dice=6 → next=16=end → push 16 (or, when dequeued next level, curr==end triggers return)
  ... (other branches also expand, but 16 is reached here as the earliest)
moves++ → moves=2

Level 2 (moves=2): dequeue curr=16 → curr==end → return moves=2
```

`snakesAndLadders` returns **2** (roll a `1` to land on the cell-`2` ladder up to `10`, then roll a `6` to reach `16`).

---

## Complexity

- **Time:** `O(n^2)` — every one of the `n*n` cells is enqueued and visited at most once, with `O(1)` work (6 dice values) per cell.
- **Space:** `O(n^2)` for `arr`, `visited`, and the BFS queue.

---

## Pattern to Remember

```text
flatten 2D boustrophedon board → 1D arr[1..n*n]
BFS from cell 1, level by level:
  for each cell in the current level, try next = curr + dice (dice in 1..6)
    if arr[next] != -1: next = arr[next]     // follow a snake/ladder, one hop only
    if unvisited: mark visited, enqueue
  moves++ after each full level
first time end is dequeued → answer = moves
```

### Key Idea

> **BFS finds minimum moves in an unweighted graph because it explores strictly in order of distance — the first time the target is dequeued, every shorter path has already been ruled out, and the level snapshot (`size = q.size()` before the inner loop) is what keeps "one BFS level" in sync with "one dice roll."**
