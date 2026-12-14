# K Queues in a Single Array

## Problem

Implement **k queues** using a single array of size `n`, supporting:

- `enqueue(x, i)` — insert `x` into queue `i`.
- `dequeue(i)` — remove and return the front element of queue `i`.
- `isEmpty(i)` — check whether queue `i` is empty.
- `isFull()` — check whether the array has any free slot left.

All `k` queues share the same underlying array, and the split between them is not fixed in advance — any queue can grow as long as the array has free space.

---

## Intuition

A naive split (`n/k` slots per queue) wastes space: one queue can overflow while another sits empty.

Instead, treat the array as a pool of free slots linked together like a **linked list embedded in an array**:

- A `next[]` array stores, for every index, the index that logically follows it.
- The same `next[]` array is reused for two purposes:
  - Inside a queue, `next[i]` points to the next element of that queue.
  - Inside the free list, `next[i]` points to the next free slot.
- `front[]` and `rear[]` (size `k`) just remember the head/tail index of each queue's linked list.

This gives every queue **dynamic size** — memory is only limited by the total array capacity, not by a fixed per-queue quota.

---

## Approach

**Setup:**

1. Allocate `arr[n]` (values), `next[n]` (links), `front[k]`, `rear[k]`.
2. Chain all indices into one free list: `next[i] = i + 1` for `i = 0..n-2`, and `next[n-1] = -1`.
3. `freeSpot = 0` (head of the free list). All `front[i] = rear[i] = -1` (empty queues).

**enqueue(x, i):**

1. If `freeSpot == -1`, array is full → return.
2. Take `index = freeSpot`, advance `freeSpot = next[index]`.
3. Store `arr[index] = x`.
4. If queue `i` is empty, `front[i] = rear[i] = index`.
   Else, link old rear to `index`: `next[rear[i]] = index`, then `rear[i] = index`.
5. Mark `index` as the new end: `next[index] = -1`.

**dequeue(i):**

1. If queue `i` is empty, return `-1`.
2. `index = front[i]`, advance `front[i] = next[index]`.
3. If queue became empty (`front[i] == -1`), also reset `rear[i] = -1`.
4. Return `index` to the free list: `next[index] = freeSpot`, `freeSpot = index`.
5. Return `arr[index]`.

**isEmpty(i):** `front[i] == -1`.

**isFull():** `freeSpot == -1`.

---

## Code

```cpp
class kQueues {
    int n, k, freeSpot;
    int *arr, *front, *rear, *next;

public:
    kQueues(int n, int k) {
        this->n = n;
        this->k = k;

        arr = new int[n];
        next = new int[n];
        front = new int[k];
        rear = new int[k];

        freeSpot = 0;

        for(int i = 0; i < n - 1; i++)
            next[i] = i + 1;
        next[n - 1] = -1;

        for(int i = 0; i < k; i++) {
            front[i] = -1;
            rear[i] = -1;
        }
    }

    void enqueue(int x, int i) {
        if(freeSpot == -1)
            return;

        int index = freeSpot;
        freeSpot = next[index];

        arr[index] = x;

        if(front[i] == -1) {
            front[i] = index;
            rear[i] = index;
        }
        else {
            next[rear[i]] = index;
            rear[i] = index;
        }

        next[index] = -1;
    }

    int dequeue(int i) {
        if(isEmpty(i))
            return -1;

        int index = front[i];
        front[i] = next[index];

        if(front[i] == -1)
            rear[i] = -1;

        next[index] = freeSpot;
        freeSpot = index;

        return arr[index];
    }

    bool isEmpty(int i) {
        return front[i] == -1;
    }

    bool isFull() {
        return freeSpot == -1;
    }
};
```

---

## Example

Consider `n = 5`, `k = 2`.

```text
Initial free list: 0 -> 1 -> 2 -> 3 -> 4 -> -1
freeSpot = 0

enqueue(10, 0)  → index 0 taken, arr[0]=10, front[0]=rear[0]=0, freeSpot=1
enqueue(20, 0)  → index 1 taken, arr[1]=20, next[0]=1, rear[0]=1, freeSpot=2
enqueue(30, 1)  → index 2 taken, arr[2]=30, front[1]=rear[1]=2, freeSpot=3

dequeue(0)      → index=front[0]=0, returns arr[0]=10
                  front[0] becomes next[0]=1
                  index 0 goes back to free list: next[0]=freeSpot(3), freeSpot=0
```

Queue 0 now holds `[20]`, queue 1 holds `[30]`, and slot 0 is free again for reuse by any queue.

---

## Complexity

- **Time:** `O(1)` for `enqueue`, `dequeue`, `isEmpty`, `isFull`.
- **Space:** `O(n + k)` — one `arr`/`next` array of size `n`, plus `front`/`rear` arrays of size `k`.

---

## Pattern to Remember

```text
next[]
  ├─ inside a queue → link to the next element of that queue
  └─ inside freeSpot chain → link to the next free slot

enqueue → pop from free list, push to queue's tail
dequeue → pop from queue's head, push to free list
```

### Key Idea

> **One shared `next[]` array plays double duty as k queues' links AND the free-slot list → dynamic-size queues in O(1) per operation, no fixed per-queue quota.**
