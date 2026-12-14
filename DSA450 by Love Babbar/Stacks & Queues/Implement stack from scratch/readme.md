# Implement Stack from Scratch (Array)

## Problem

Implement a stack using a fixed-size array with:

- `push(x)` — insert at top
- `pop()` — remove top
- `peek()` — return top without removing
- `isEmpty()` / `isFull()`

LIFO: last inserted element is removed first.

---

## Intuition

Keep an integer `top` as the index of the current top element.

```text
top = -1        → empty
top = size - 1  → full
```

Push increments `top` then writes.  
Pop decrements `top` (no need to clear the old value).

---

## Approach

### Construction

Allocate `arr[n]`, set `top = -1`.

### Push

If not full → `++top; arr[top] = x`.

### Pop

If not empty → `top--`.

### Peek

If empty → `-1`, else `arr[top]`.

---

## Code

```cpp
class myStack {
    int *arr;
    int top;
    int size;
  public:
    myStack(int n) {
        arr = new int[n];
        top = -1;
        size = n;
    }

    bool isEmpty() {
        return top == -1;
    }

    bool isFull() {
        return top == size - 1;
    }

    void push(int x) {
        if(isFull())
            return;
        ++top;
        arr[top] = x;
    }

    void pop() {
        if(isEmpty())
            return;
        top--;
    }

    int peek() {
        if(isEmpty())
            return -1;
        return arr[top];
    }
};
```

---

## Example

```text
push(10) → top=0, [10]
push(20) → top=1, [10,20]
peek()   → 20
pop()    → top=0
peek()   → 10
```

---

## Complexity

- **Time:** `O(1)` per operation.
- **Space:** `O(n)` for the array.

---

## Pattern to Remember

```text
push → top++, write arr[top]
pop  → top--
peek → arr[top]
empty → top == -1
full  → top == size-1
```

### Key Idea

> **Stack = array + a single top index (LIFO).**
