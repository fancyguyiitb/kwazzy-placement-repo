# Check if a Binary Tree is a (Max) Heap

## Problem

Given a binary tree, determine whether it satisfies **both** properties required of a binary max-heap:

1. **Structural property:** the tree must be a **complete binary tree** — every level fully filled except possibly the last, which is filled left to right with no gaps.
2. **Heap-order property:** every node's value must be `>=` both its children's values.

Examples:

```text
      10                    10
     /  \                  /  \
    5    6        vs      5    6
   / \                   /
  2   3                 2       (missing right child before a later node exists → not complete)

Left tree: complete + max-heap-ordered → true
Right tree: not complete → false
```

---

## Intuition

The two properties are independent checks, so verify each separately and `AND` the results.

**Completeness** is a **shape** question, best answered with a **level-order (BFS) traversal**: walk the tree level by level, including `null` children as placeholders. In a complete tree, once you encounter a `null` child, **every node processed after that point must also be null** — any real node appearing after a gap means the tree isn't filled left-to-right without holes.

**Heap-order** is a **value** question, naturally checked with a simple **recursive traversal**: at each node, confirm it's `>=` both children, then recurse into each child.

---

## Approach

**`isHeap(tree)`:** return `isCompleteBST(tree) && isHeapCheck(tree)` — both must hold.

**Completeness check (BFS):**

1. Push `root` into a queue. Track a flag `nullFound = false`.
2. While the queue isn't empty, pop `curr`:
   - If `curr` is non-null:
     - If `nullFound` is already `true`, a real node showed up *after* a gap → return `false` (not complete).
     - Otherwise push `curr->left` and `curr->right` (even if they're null — nulls get processed next and may flip `nullFound`).
   - If `curr` is null, set `nullFound = true`.
3. If the queue drains without violation, return `true`.

**Heap-order check (recursive):**

1. Base case: null node → `true` (vacuously satisfies the property).
2. If `root->left` exists and its value `> root->data` → violates max-heap → `false`.
3. If `root->right` exists and its value `> root->data` → violates max-heap → `false`.
4. Otherwise, recurse: `isHeapCheck(left) && isHeapCheck(right)`.

---

## Code

```cpp
/*
class Node {
   public:
    int data;
    Node *left;
    Node *right;

    Node(int val) {
        data = val;
        left = right = NULL;
    }
};
*/

class Solution {
  public:
    bool isHeap(Node* tree) {
        return isCompleteBST(tree) && isHeapCheck(tree);
    }

    bool isCompleteBST(Node* root) {
        // all levels must be completely filled, except possibly the last,
        // and the last level must be filled left to right
        queue<Node*> q;
        q.push(root);
        bool nullFound = false;

        while(!q.empty()) {
            Node* curr = q.front();
            q.pop();

            if(curr) {
                // null has already been found, so a real node here breaks completeness
                if(nullFound)
                    return false;
                q.push(curr->left);
                q.push(curr->right);
            }
            else
                nullFound = true;
        }

        // after all this, we can return true
        return true;
    }

    bool isHeapCheck(Node* root) {
        if(!root)
            return true;

        if(root->left && root->left->data > root->data)
            return false;
        if(root->right && root->right->data > root->data)
            return false;

        return isHeapCheck(root->left) && isHeapCheck(root->right);
    }
};
```

> **Naming note:** `isCompleteBST` is misnamed — it only checks **completeness** (the shape), not any BST ordering property. Nothing about it inspects node values.

---

## Example

Consider:

```text
      10
     /  \
    5    6
   / \
  2   3
```

**Completeness (BFS):** queue processes `10, 5, 6, 2, 3, null, null, null, null`.
No real node ever follows a `null` → `isCompleteBST` returns `true`.

**Heap-order (recursive):**

```text
isHeapCheck(10): left(5)<=10 ✓, right(6)<=10 ✓ → recurse
  isHeapCheck(5): left(2)<=5 ✓, right(3)<=5 ✓ → recurse
    isHeapCheck(2): no children → true
    isHeapCheck(3): no children → true
  isHeapCheck(6): no children → true
```

All checks pass → `isHeap` returns **true**.

---

## Complexity

- **Time:** `O(n)` — BFS visits every node (and null placeholder) once; the recursive check also visits every node once.
- **Space:** `O(n)` — the BFS queue can hold up to `O(n)` nodes at the widest level; the recursion stack is `O(h)` (tree height).

---

## Pattern to Remember

```text
isHeap = isComplete(shape, via BFS + "no real node after a null") 
         AND
         isHeapOrdered(values, via recursive parent >= children check)
```

### Key Idea

> **Shape and value-order are independent properties of a heap — check completeness with level-order BFS (first null ends real nodes) and heap-order with a simple top-down recursive comparison, then AND the results.**
