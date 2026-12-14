# Implement Queue from Scratch (Array)

## Problem

Implement a queue using a fixed-size array with these operations:

- `enqueue(x)` — insert at rear
- `dequeue()` — remove from front
- `getFront()` / `getRear()` — peek ends
- `isEmpty()` / `isFull()`

FIFO: first inserted element is removed first.

---

## Intuition

Maintain two pointers on an array:

- `front` → index of the current front element
- `rear` → index of the **next empty** slot for insertion

```text
front == rear  → empty
rear  == size  → full (linear queue)
```

---

## Approach

### Construction

Allocate `arr[n]`, set `front = rear = 0`.

### Enqueue

If not full → `arr[rear++] = x`.

### Dequeue

If not empty → move `front` forward.  
If queue becomes empty (`front == rear`), reset both to `0` to reuse space from the start.

### Peeks

- Front → `arr[front]`
- Rear → `arr[rear - 1]` (because `rear` points past the last element)

---

## Code

```cpp
class myQueue {
    int *arr;
    int size;
    int front;
    int rear;
  public:
    myQueue(int n) {
        arr = new int[n];
        size = n;
        front = 0;
        rear = 0;
    }

    bool isEmpty() {
        return front == rear;
    }

    bool isFull() {
        return rear == size;
    }

    void enqueue(int x) {
        if(isFull())
            return;
        arr[rear++] = x;
    }

    void dequeue() {
        if(isEmpty())
            return;

        arr[front++] = -1;
        if(front == rear) {
            front = 0;
            rear = 0;
        }
    }

    int getFront() {
        if(isEmpty())
            return -1;
        return arr[front];
    }

    int getRear() {
        if(isEmpty())
            return -1;
        return arr[rear - 1];
    }
};
```

---

## Example

```text
enqueue(10) → [10]       front=0 rear=1
enqueue(20) → [10,20]    front=0 rear=2
getFront()  → 10
dequeue()   → [_,20]     front=1 rear=2
getRear()   → 20
```

---

## Complexity

- **Time:** `O(1)` per operation.
- **Space:** `O(n)` for the array.

---

## Pattern to Remember

```text
enqueue → write at rear, rear++
dequeue → front++
empty   → front == rear
full    → rear == size
```

### Key Idea

> **Queue = two pointers on an array; rear inserts, front removes (FIFO).**

> Note: this is a **linear** queue (space after dequeue is not always reused unless reset when empty). A circular queue would wrap indices with `% size`.
