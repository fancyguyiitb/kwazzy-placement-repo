# Clone a Graph

Given a reference to a node in a connected undirected graph (where each `Node` holds a `val` and a list of `neighbors`), produces a completely independent **deep copy** of the entire graph — new `Node` objects throughout, wired up with the same connectivity — using BFS with a hashmap from original node to its clone.

## Class: `Solution`

| Member | Description |
|---|---|
| `Node* cloneGraph(Node* node)` | BFS's outward from `node`, using `mp` (original → clone) to ensure each original node is cloned exactly once, and wiring each clone's `neighbors` list to point at the *cloned* versions of the original's neighbors. |

## Intuition

The graph can contain cycles (it's explicitly a general graph, not a tree), so a naive "clone this node, then recursively clone each neighbor" approach would loop forever the moment it revisits a node it's already cloning. The fix is the same one used for cycle detection and traversal in general: track visited nodes — but here, "visited" needs to carry more information than a boolean, since later steps need to look up *which clone* corresponds to a given original node in order to wire up neighbor pointers correctly. A hashmap `unordered_map<Node*, Node*>` from original to clone serves both purposes at once: its presence-check (`mp.find(...)`) plays the role of a visited set, and its value gives direct access to the clone whenever any other node needs to point at it.

The other subtlety: a node's clone must be created (or already exist) *before* anything can add it to another clone's `neighbors` list. That's why a neighbor is cloned (and enqueued for its own later processing) the moment it's *first discovered* while scanning some other node's neighbor list — not later when it's dequeued — ensuring `mp[neighbor]` is always ready to be pushed into `mp[front]->neighbors` regardless of whether this is the first or a later time that neighbor relationship is encountered.

## How it works

1. If `node` is `null`, there's nothing to clone — return `nullptr`.
2. Create the clone of the starting node immediately: `mp[node] = new Node(node->val)`, and push `node` (the original) onto the BFS queue.
3. While the queue isn't empty, dequeue `front` (an **original** node) and iterate its `neighbors`:
   - If `neighbor` hasn't been cloned yet (`mp.find(neighbor) == mp.end()`), clone it now (`mp[neighbor] = new Node(neighbor->val)`) and enqueue it, so its own neighbors get processed later.
   - Either way (freshly cloned or already existing), append the neighbor's clone to the current node's clone's neighbor list: `mp[front]->neighbors.push_back(mp[neighbor])`.
4. Once the queue empties, every original node has been cloned exactly once and every clone's `neighbors` list has been fully wired up. Return `mp[node]`, the clone of the starting node.

## Dry run

A triangle graph: three mutually-connected nodes, `1 — 2 — 3 — 1`.

```
node1.neighbors = [node2, node3]
node2.neighbors = [node1, node3]
node3.neighbors = [node1, node2]
```

`cloneGraph(node1)`:

- **Setup**: `mp[node1] = clone1` (a new `Node(1)`). Queue: `[node1]`.
- **Dequeue `node1`** (neighbors `[node2, node3]`):
  - `node2` not yet cloned → `mp[node2] = clone2`, enqueue `node2`. Append: `clone1.neighbors = [clone2]`.
  - `node3` not yet cloned → `mp[node3] = clone3`, enqueue `node3`. Append: `clone1.neighbors = [clone2, clone3]`.
  - Queue: `[node2, node3]`.
- **Dequeue `node2`** (neighbors `[node1, node3]`):
  - `node1` already cloned (`clone1`) → just append: `clone2.neighbors = [clone1]`.
  - `node3` already cloned (`clone3`) → append: `clone2.neighbors = [clone1, clone3]`.
  - Queue: `[node3]`.
- **Dequeue `node3`** (neighbors `[node1, node2]`):
  - Both already cloned → append both: `clone3.neighbors = [clone1, clone2]`.
  - Queue: `[]`.

Result: `clone1.neighbors=[clone2,clone3]`, `clone2.neighbors=[clone1,clone3]`, `clone3.neighbors=[clone1,clone2]` — the exact same triangle structure, but built entirely from new `Node` objects with no shared pointers back to the original graph.

## Complexity

- Time: O(V + E) — every node is dequeued once, and every neighbor slot across all nodes is visited exactly once
- Space: O(V) for `mp` and the queue, plus O(V + E) for the cloned graph itself
