# LRU Cache Implementation

## Problem

Design a **Least Recently Used (LRU) cache** with a fixed `capacity` that supports:

- `get(key)` — return the value if `key` exists, else `-1`. Accessing a key marks it as most recently used.
- `put(key, value)` — insert or update the value for `key`. Marks it as most recently used. If inserting a new key exceeds `capacity`, evict the **least recently used** key first.

Both operations must run in `O(1)`.

---

## Intuition

`O(1)` lookup by key screams **hash map**. `O(1)` "move to front" / "evict from the back" screams **doubly linked list** (DLL) — unlike a singly linked list or array, a DLL lets you unlink and relink a node in `O(1)` given just a pointer to it, with no shifting.

Combine both:

- **Map:** `key → Node*`, for instant lookup.
- **DLL:** ordered by recency — front = most recently used, back = least recently used.

Every `get`/`put` on an existing key does the same two steps: unlink the node from wherever it sits, then relink it at the front. Eviction is just "delete the node before `tail`."

---

## Approach

**Setup:**

1. Use dummy `head` and `tail` sentinel nodes so every real node always has a valid `prev`/`next` — no null checks needed at the boundaries.
2. `head->next = tail`, `tail->prev = head` initially (empty list).
3. `mp`: `unordered_map<int, Node*>` for `O(1)` key lookup.

**Helpers:**

- `deleteNode(node)` — unlink `node` from the DLL by connecting its neighbors to each other.
- `addNode(node)` — insert `node` right after `head` (the most-recently-used slot).

**get(key):**

1. If `key` not in `mp`, return `-1`.
2. Otherwise, save `mp[key]->data`, then `deleteNode` + `addNode` to move it to the front.
3. Return the saved value.

**put(key, value):**

1. If `key` already in `mp`: update `mp[key]->data`, then `deleteNode` + `addNode` to move it to the front.
2. Else (new key):
   - If `mp.size() == capacity`, evict the LRU node — `tail->prev` — by erasing it from `mp`, unlinking it, and deleting it.
   - Create a new node, store it in `mp`, and `addNode` it at the front.

---

## Code

```cpp
class LRUCache {
    struct Node {
        int key, data;
        Node* prev;
        Node* next;

        Node(int key, int data) {
            this->key = key;
            this->data = data;
            this->prev = NULL;
            this->next = NULL;
        }
    };

    int capacity;
    // <key, address of the node>
    unordered_map<int, Node*> mp;
    Node* head, *tail;

  public:
    LRUCache(int cap) {
        this->capacity = cap;
        head = new Node(-1, -1);
        tail = new Node(-1, -1);
        head->next = tail;
        tail->prev = head;
    }

    void deleteNode(Node* nodeToDelete) {
        Node* prevNode = nodeToDelete->prev;
        Node* nextNode = nodeToDelete->next;
        prevNode->next = nextNode;
        nextNode->prev = prevNode;
    }

    void addNode(Node* nodeToAdd) {
        Node* headNext = head->next;
        nodeToAdd->next = headNext;
        headNext->prev = nodeToAdd;
        head->next = nodeToAdd;
        nodeToAdd->prev = head;
    }

    int get(int key) {
        if(mp.find(key) != mp.end()) {
            int ans = mp[key]->data;

            deleteNode(mp[key]);
            addNode(mp[key]);

            return ans;
        }

        return -1;
    }

    void put(int key, int value) {
        if(mp.find(key) != mp.end()) {
            mp[key]->data = value;

            Node* nodeToShift = mp[key];
            deleteNode(nodeToShift);
            addNode(nodeToShift);
        }
        else {
            if(mp.size() == capacity) {
                Node* nodeToDelete = tail->prev;
                mp.erase(nodeToDelete->key);
                deleteNode(nodeToDelete);
                delete nodeToDelete;
            }

            Node* newNode = new Node(key, value);
            mp[key] = newNode;
            addNode(newNode);
        }
    }
};
```

---

## Example

Consider `capacity = 2`:

```text
put(1, 10)  → DLL: [1] , map: {1}
put(2, 20)  → DLL: [2, 1] , map: {1, 2}
get(1)      → returns 10, DLL becomes [1, 2]   (1 moved to front)
put(3, 30)  → capacity full, evict LRU = 2 (tail->prev)
              DLL: [3, 1] , map: {1, 3}
get(2)      → not found, returns -1
get(3)      → returns 30, DLL: [3, 1]
```

---

## Complexity

- **Time:** `O(1)` for both `get` and `put` — hash map lookup + constant DLL pointer rewiring.
- **Space:** `O(capacity)` — one map entry and one DLL node per cached key.

---

## Pattern to Remember

```text
key → map → Node* (O(1) lookup)
                ↓
        deleteNode (unlink)
                ↓
         addNode at head (mark as MRU)

cache full → evict tail->prev (LRU) before inserting new node
```

### Key Idea

> **Hash map for O(1) access + doubly linked list for O(1) reordering/eviction → LRU cache in O(1) per operation.**
