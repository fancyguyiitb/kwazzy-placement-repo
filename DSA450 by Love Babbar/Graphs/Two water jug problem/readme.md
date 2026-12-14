# Two Water Jug Problem

## Problem

Given two jugs of capacity `m` and `n` litres (no measuring marks) and an unlimited water supply, find the **minimum number of operations** (fill a jug, empty a jug, or pour one jug into the other) needed to get exactly `d` litres in **either** jug. Return `-1` if it's impossible.

Examples:

```text
m = 3, n = 5, d = 4 → 6
m = 2, n = 6, d = 5 → -1
```

---

## Intuition

Every reachable "state" of the puzzle is just a pair `(jug1, jug2)` — how much water is currently in each jug. From any state, there are exactly **6 primitive moves**: fill jug1, fill jug2, empty jug1, empty jug2, pour jug1 into jug2, pour jug2 into jug1. That's a small, fixed branching factor from every node of an implicit graph where nodes are states and edges are these 6 moves — so **BFS** is the natural tool: it explores states level by level, and the level at which a state with `d` litres in a jug is first reached is the minimum number of operations.

---

## Approach

1. `visited[a][b]` tracks whether state `(jug1=a, jug2=b)` has already been expanded — every state fits within the fixed capacities `[0, m] × [0, n]`, so a dense 2D table works as the "seen" set.
2. BFS from the empty state `(0, 0, steps=0)`.
3. On dequeuing `(jug1, jug2, steps)`:
   - If already visited, skip it (it can be pushed multiple times before being dequeued once, since `visited` is only set at dequeue time).
   - If `jug1 == d || jug2 == d`, this is the first (and therefore shortest) time this goal was reached — return `steps`.
   - Otherwise mark it visited and push all 6 resulting states with `steps + 1`:
     1. **Fill jug1**: `(m, jug2)`.
     2. **Fill jug2**: `(jug1, n)`.
     3. **Pour jug1 → jug2**: if it all fits (`jug1 + jug2 <= n`), jug1 empties into jug2: `(0, jug1+jug2)`; otherwise jug2 fills up and jug1 keeps the overflow: `(jug1 - (n - jug2), n)`.
     4. **Pour jug2 → jug1**: symmetric to (3), capped by jug1's capacity `m`.
     5. **Empty jug1**: `(0, jug2)`.
     6. **Empty jug2**: `(jug1, 0)`.
4. If the queue empties without ever reaching `d`, return `-1`.

---

## Code

```cpp
class Solution {
  public:
    int minSteps(int m, int n, int d) {
        // visited[a][b] = has the state "jug1 holds a litres, jug2 holds b litres" already been
        // dequeued and expanded? Every (a, b) pair is bounded by the jug capacities, so a dense
        // (m+1) x (n+1) table is a valid, simple hash for this specific state space.
        vector<vector<int>> visited(m + 1, vector<int>(n + 1, 0));

        //create a queue for bfs
        queue<vector<int>> q;
        q.push({0, 0, 0}); //{jug1, jug2, steps}

        while(!q.empty()) {
            int jug1 = q.front()[0];
            int jug2 = q.front()[1];
            int steps = q.front()[2];
            q.pop();

            //if we have already visited this state, continue
            // (states can be pushed onto the queue multiple times via different operations before
            // any of those copies is dequeued, since we only mark visited[][] at dequeue time)
            if(visited[jug1][jug2])
                continue;

            //if we have reached the target, return the steps
            // BFS explores level by level (steps increases by exactly 1 per push), so the first
            // time any state with d litres in a jug is dequeued, `steps` is guaranteed minimal
            if(jug1 == d || jug2 == d)
                return steps;

            //mark this state as visited
            visited[jug1][jug2] = 1;

            //try all possible operations
            // every jug-pouring puzzle move reduces to these 6 primitives; from any state, trying
            // all 6 and letting BFS prune the search covers every reachable state exhaustively

            //1. Fill jug1 completely from the tap
            q.push({m, jug2, steps + 1});
            //2. Fill jug2 completely from the tap
            q.push({jug1, n, steps + 1});
            //3. Empty jug1 into jug2 (jug1 -> jug2), capped by jug2's remaining capacity (n - jug2)
            if(jug1 + jug2 <= n)
                q.push({0, jug1 + jug2, steps + 1});
            else
                q.push({jug1 - (n - jug2), n, steps + 1});
            //4. Empty jug2 into jug1 (jug2 -> jug1), capped by jug1's remaining capacity (m - jug1)
            if(jug1 + jug2 <= m)
                q.push({jug1 + jug2, 0, steps + 1});
            else
                q.push({m, jug2 - (m - jug1), steps + 1});
            //5. Empty jug1 out onto the ground
            q.push({0, jug2, steps + 1});
            //6. Empty jug2 out onto the ground
            q.push({jug1, 0, steps + 1});
        }
        return -1;
    }
};
```

---

## Example

Consider `m = 2`, `n = 3`, `d = 1`:

```text
Start: (0,0,0)

Dequeue (0,0,0): not visited, jug1!=1, jug2!=1 → mark visited, push:
  (2,0,1) fill jug1
  (0,3,1) fill jug2
  (0,0,1) pour jug1->jug2 (0+0<=3 → 0,0)
  (0,0,1) pour jug2->jug1 (0+0<=2 → 0,0)
  (0,0,1) empty jug1
  (0,0,1) empty jug2

Dequeue (2,0,1): not visited, jug1=2!=1, jug2=0!=1 → mark visited, push 6 states with steps=2
  (includes pour jug1->jug2: 2+0<=3 → (0,2,2))

Dequeue (0,3,1): not visited, mark visited, push 6 states with steps=2
  (includes pour jug2->jug1: 0+3>2 → (2, 3-(2-0)=1, 2))   ← jug2 becomes 1!

Dequeue (0,0,1): visited → skip
... (skip remaining duplicate (0,0,1) entries)

Dequeue (0,2,2): not visited, jug1=0, jug2=2 → not target yet, mark visited, expand...
Dequeue (2,1,2): not visited, jug1=2, jug2=1 → jug2 == d(1) → return steps = 2
```

`minSteps` returns **2** (fill jug2 to 3, pour into jug1 (capacity 2) — jug2 is left with `3-2=1` litre).

---

## Complexity

- **Time:** `O(m · n)` — at most `(m+1) × (n+1)` distinct states are ever dequeued and expanded (each in `O(1)`, pushing 6 successors).
- **Space:** `O(m · n)` for the `visited` table and the BFS queue (which can temporarily hold several times that many entries, since states are pushed before being deduplicated).

---

## Pattern to Remember

```text
state = (jug1, jug2)
BFS from (0, 0), level = steps taken
6 moves per state: fill jug1, fill jug2, empty jug1, empty jug2, pour jug1->jug2, pour jug2->jug1
first state with jug1==d or jug2==d dequeued → answer = its step count
```

### Key Idea

> **Any puzzle where "state" is small and finite, and every move is one of a fixed small set of primitive transitions, reduces to BFS over an implicit state graph — the puzzle's physical rules just become the edge-generation logic, and BFS guarantees the first solution found used the fewest moves.**
