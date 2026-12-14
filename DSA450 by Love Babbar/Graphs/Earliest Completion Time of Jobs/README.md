# Earliest Completion Time of Jobs

Given `V` jobs (1-indexed) and a list of directed prerequisite edges `[u, v]` (job `v` depends on job `u` — `u` must finish before `v` can start), where every job takes exactly **1 unit of time** and independent jobs can run in parallel, finds the earliest completion time of every job.

## Class: `Solution`

| Member | Description |
|---|---|
| `vector<int> minTime(int V, vector<vector<int>> &edges)` | Builds a dependency adjacency list, then uses Kahn's-algorithm-style BFS (topological order by indegree) to propagate earliest completion times forward through the dependency DAG. |

## Intuition

This is [DAG shortest path](../Theory/Shortest%20path%20in%20DAG/README.md)'s sibling problem, but maximizing instead of minimizing, and with a fixed edge cost of `1` rather than arbitrary weights: a job's earliest completion time isn't determined by its *fastest* prerequisite — it can only start once **every** one of its prerequisites has finished, so it's governed by its **slowest** (latest-finishing) prerequisite. That's exactly why the relaxation step uses `max` instead of the `min` seen in ordinary shortest-path relaxation: `result[nbr] = max(result[nbr], result[node] + 1)` keeps raising `nbr`'s completion time to match whichever already-processed prerequisite finishes last, plus the one time unit `nbr` itself takes.

Processing nodes via Kahn's algorithm (indegree-based BFS, same technique as [topological sort](../Theory/Topological%20Sort%20%28V.%20Imp.%29/Using%20BFS/README.md)) guarantees every prerequisite of a node has already been fully processed — and its `result[]` value finalized — by the time that node's own indegree reaches `0` and it gets dequeued, so no job's completion time is read before it's had every chance to be maximized.

## How it works

1. Build the adjacency list `adj` from `edges` (directed, `u -> v` only — `v` depends on `u`), sized `V+1` to allow direct 1-indexed access.
2. Compute `indegree[nbr]` for every node by scanning every adjacency list — this counts, for each job, how many prerequisites it has.
3. Any job with `indegree == 0` has no prerequisites, so it can start (and finish) immediately: seed `result[i] = 1` for those, and push them onto the BFS queue.
4. Process the queue: pop `node`, and for each dependent job `nbr` in `adj[node]`:
   - Decrement `indegree[nbr]` (one of `nbr`'s prerequisites — `node` — is now accounted for).
   - Relax: `result[nbr] = max(result[nbr], result[node] + 1)` — `nbr` can't finish before `node` finishes plus its own one time unit, and this must hold for *every* prerequisite of `nbr`, hence the running `max`.
   - Once `indegree[nbr]` reaches `0`, every prerequisite of `nbr` has now been processed and `result[nbr]` is final — push `nbr` onto the queue.
5. `result` is built 1-indexed (`result[0]` is an unused placeholder); `result.erase(result.begin())` drops that placeholder before returning, leaving `result[i-1]` = completion time of job `i`.

## Dry run

Edges: `[[1,3],[2,3],[3,4],[4,5],[4,6]]`, `V = 6` — jobs `1` and `2` are both prerequisites of `3`; `3` is a prerequisite of `4`; `4` is a prerequisite of both `5` and `6`.

```
1 ─┐
   ├─► 3 ─► 4 ─┬─► 5
2 ─┘           └─► 6
```

Indegrees: `1:0`, `2:0`, `3:2`, `4:1`, `5:1`, `6:1`. Initial queue: `[1, 2]`, `result[1]=1`, `result[2]=1`.

| Pop | Relax neighbor | Update |
|---|---|---|
| `1` | `3`: `indegree[3]` 2→1; `result[3] = max(0, result[1]+1) = 2` | not pushed yet (`indegree[3]=1 != 0`) |
| `2` | `3`: `indegree[3]` 1→0; `result[3] = max(2, result[2]+1) = max(2,2) = 2` | push `3` |
| `3` | `4`: `indegree[4]` 1→0; `result[4] = max(0, result[3]+1) = 3` | push `4` |
| `4` | `5`: `indegree[5]` 1→0; `result[5] = max(0, result[4]+1) = 4`; `6`: `indegree[6]` 1→0; `result[6] = max(0, result[4]+1) = 4` | push `5`, `6` |
| `5` | no neighbors | — |
| `6` | no neighbors | — |

Final (1-indexed) `result = [1, 1, 2, 3, 4, 4]` for jobs `1..6` — jobs `1` and `2` finish immediately (time `1`, no prerequisites); job `3` waits for both, finishing at `max(1,1)+1 = 2`; job `4` waits for `3`, finishing at `2+1 = 3`; jobs `5` and `6` both wait for `4`, each finishing at `3+1 = 4`.

## Complexity

- Time: O(V + E) — building `adj`/`indegree` and the BFS relaxation pass are each O(V + E)
- Space: O(V + E) for `adj`, plus O(V) for `indegree`, `result`, and the queue

## Note

`result.erase(result.begin())` is an O(V) operation (every remaining element shifts down by one index) purely to strip the unused 1-indexing placeholder — functionally correct, but a `vector<int> result(V, 0)` sized to `V` from the start, with all accesses offset by `-1` (or, equivalently, returning `vector<int>(result.begin()+1, result.end())` to build a fresh vector instead of erasing in place), would avoid that extra shift. A minor efficiency nitpick, not a correctness issue.
