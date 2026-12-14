# Reverse Level Order Traversal of a Binary Tree

## Problem

Given the root of a binary tree, return its traversal **level by level, bottom to top**, with nodes **left to right within each level**.

Example:

```text
      1
     / \
    2   3
   /
  4
→ [4, 2, 3, 1]
```

Builds on [Level order traversal](../Level%20order%20traversal/readme.md) — same BFS mechanism, with a clever queue/stack combination to flip the order.

---

## Intuition

A plain BFS visits nodes top-to-bottom, left-to-right. Two changes turn that into bottom-to-top, left-to-right:

1. **Reverse top-to-bottom → bottom-to-top:** push every visited value onto a **stack** instead of appending straight to the answer — a stack naturally reverses the whole sequence, so popping it all at the end puts the last level first.
2. **But reversing everything also reverses left-to-right → right-to-left within each level**, which needs correcting. The fix: when enqueueing children, push the **right child before the left child** (instead of the usual left-before-right). This makes the queue dequeue each level in right-to-left order — and since the stack then reverses *that* too, each level comes back out left-to-right.

---

## Approach

1. If `root` is null, return an empty result.
2. BFS with a queue, starting from `root`.
3. For each popped node: push its value onto a stack, then enqueue its **right** child before its **left** child.
4. Once the queue is empty, pop everything off the stack into the answer (LIFO order naturally reverses the whole sequence).

---

## Bug found and fixed

**Null-pointer crash on an empty tree:** the original code did `q.push(root)` unconditionally with no null check. For `root == nullptr`, this pushed a null pointer into the queue, and the loop then dereferenced it with `front->data`, crashing.

**Confirmed via a compiled test:** calling `reverseLevelOrder(nullptr)` segfaulted (exit code 139 / SIGSEGV).

**Fix:** added `if(!root) return ans;` before touching the queue, matching the null-guard every other traversal file in this folder already has.

**Re-verified:** empty-tree input now safely returns size `0`, and the non-empty example above still correctly produces `[4, 2, 3, 1]`.

---

## Code

```cpp
class Solution {
  public:
    vector<int> reverseLevelOrder(Node *root) {
        // we do normal LOT but use a stack to store the elements, and process right subtree before left subtree
        vector<int> ans;

        // BUG FIX: original code unconditionally did `q.push(root)` with no null check, so an
        // empty tree pushed a nullptr into the queue; the loop then did `front->data` on that
        // nullptr and crashed. Confirmed via a compiled test: calling reverseLevelOrder(nullptr)
        // segfaulted. Guarding against it here matches every other traversal in this folder.
        if(!root)
            return ans;

        stack<int> st;
        queue<Node*> q;
        q.push(root);
        
        while(!q.empty()) {
            Node* front = q.front();
            q.pop();
            
            //push element into stack isntead of ans
            st.push(front->data);
            
            //process right subtree first
            if(front->right)
                q.push(front->right);
                
            if(front->left)
                q.push(front->left);
        }
        
        while(!st.empty()) {
            ans.push_back(st.top());
            st.pop();
        }
        
        return ans;
    }
};
```

---

## Example

Consider:

```text
      1
     / \
    2   3
   /
  4
```

```text
q=[1]
pop 1 -> st=[1], push right(3) then left(2) -> q=[3,2]
pop 3 -> st=[1,3], no children -> q=[2]
pop 2 -> st=[1,3,2], push right(null), left(4) -> q=[4]
pop 4 -> st=[1,3,2,4], no children -> q=[]

pop stack (LIFO): 4, 2, 3, 1
```

`reverseLevelOrder(root)` returns **`[4, 2, 3, 1]`**.

---

## Complexity

- **Time:** `O(n)` — every node pushed/popped from the queue and stack exactly once.
- **Space:** `O(n)` for the queue, stack, and output combined.

---

## Pattern to Remember

```text
reverseLevelOrder(root):
  if root == null: return []
  q = [root]; st = []
  while q not empty:
    node = q.pop_front()
    st.push(node.data)
    if node.right: q.push(node.right)   // RIGHT before left — flips within-level order
    if node.left:  q.push(node.left)
  return reverse-pop everything from st
```

### Key Idea

> **Two reversals compose: flipping the enqueue order (right before left) inverts the within-level order, and routing through a stack inverts the across-level order — stacked together, a plain BFS becomes exactly "bottom-to-top, left-to-right" with no extra bookkeeping about levels or depths needed.**
