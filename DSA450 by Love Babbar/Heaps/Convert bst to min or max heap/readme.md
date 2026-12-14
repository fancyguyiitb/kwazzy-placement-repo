# Convert BST to Min Heap / Max Heap

## Problem

Given a **Binary Search Tree (BST)** that is also a **complete binary tree**, convert it into a **Min Heap** (or **Max Heap**) — same shape, but the parent/child ordering must now satisfy the heap property instead of the BST property.

Examples:

```text
BST:            MinHeap:          MaxHeap:
     4               2                 8
    / \             / \               / \
   2   6    →      4   6      or     4   6
  / \ / \         / \  / \          / \  / \
 1  3 5  7       1  3 5  7         1  3 5  7
```

---

## Intuition

Two properties of the input make this easy:

1. **In-order traversal of a BST gives a sorted array.**
2. **The tree is a complete binary tree** — its **pre-order** traversal visits nodes in the exact same shape-order every time (level-by-level-ish structural order), so if you overwrite node values in pre-order using values from a sorted sequence, the shape never changes, only the values do.

So: extract the BST's values via in-order traversal (this gives them sorted ascending). Then walk the tree in pre-order and overwrite each node's value from that sorted array — reading it **front-to-back for a min heap**, or **back-to-front for a max heap**.

Why this produces a valid heap: pre-order visits a parent strictly before its children. Feeding values in ascending order (min heap) or descending order (max heap) guarantees each parent gets a value that is `<=` (or `>=`) everything assigned to its subtree afterward, since all later-assigned values come later in the same monotonic sequence.

---

## Approach (shared by both)

1. **In-order traversal:** collect all node values into `inorder` — this is sorted ascending because the input is a valid BST.
2. **Pre-order traversal:** walk the tree in pre-order, overwriting `root->data` from `inorder` using an index that:
   - **Min heap:** starts at `0` and increments (`index++`) — smallest values land at/near the root first.
   - **Max heap:** starts at `inorder.size() - 1` and decrements (`index--`) — largest values land at/near the root first.
3. The tree's shape is untouched throughout — only values change.

---

## Code — Min Heap

```cpp
class Solution {
  public:
    void convertToMinHeap(Node* root) {
        // in-order traversal of bst gives us a sorted array,
        // then we can build a min heap from the sorted array using preorder traversal

        // since bst is already a complete tree, we can just populate it using preorder traversal
        vector<int> inorder;
        inorderTraversal(root, inorder);
        int index = 0;
        preorderTraversal(root, inorder, index);
    }

    void inorderTraversal(Node* root, vector<int>& inorder) {
        if(!root)
            return;
        inorderTraversal(root->left, inorder);
        inorder.push_back(root->data);
        inorderTraversal(root->right, inorder);
    }

    void preorderTraversal(Node* root, vector<int>& inorder, int& index) {
        if(!root)
            return;
        root->data = inorder[index++];
        preorderTraversal(root->left, inorder, index);
        preorderTraversal(root->right, inorder, index);
    }
};
```

## Code — Max Heap

```cpp
class Solution {
  public:
    void convertToMaxHeap(Node* root) {
        // in-order traversal of bst gives us a sorted array,
        // then we can build a max heap from the sorted array using preorder traversal

        // since bst is already a complete tree, we can just populate it using preorder traversal
        vector<int> inorder;
        inorderTraversal(root, inorder);
        int index = inorder.size() - 1;
        preorderTraversal(root, inorder, index);
    }

    void inorderTraversal(Node* root, vector<int>& inorder) {
        if(!root)
            return;
        inorderTraversal(root->left, inorder);
        inorder.push_back(root->data);
        inorderTraversal(root->right, inorder);
    }

    void preorderTraversal(Node* root, vector<int>& inorder, int& index) {
        if(!root)
            return;
        root->data = inorder[index--];
        preorderTraversal(root->left, inorder, index);
        preorderTraversal(root->right, inorder, index);
    }
};

// N > L && N > R && R > L => N > R > L
```

---

## Example

Consider the BST:

```text
     4
    / \
   2   6
  / \ / \
 1  3 5  7
```

**In-order traversal:** `[1, 2, 3, 4, 5, 6, 7]` (sorted ascending).

**Min heap** — pre-order visits `4, 2, 1, 3, 6, 5, 7`, assign `inorder[0..6]` in that visiting order:

```text
node visited 1st (root, was 4)   ← inorder[0]=1
node visited 2nd (was 2)         ← inorder[1]=2
node visited 3rd (was 1)         ← inorder[2]=3
node visited 4th (was 3)         ← inorder[3]=4
node visited 5th (was 6)         ← inorder[4]=5
node visited 6th (was 5)         ← inorder[5]=6
node visited 7th (was 7)         ← inorder[6]=7
```

Result:

```text
     1
    / \
   2   5
  / \ / \
 3  4 6  7
```

Every parent `<=` its children ✓.

**Max heap** — same pre-order visiting, but assign `inorder[6..0]` (descending):

```text
root       ← inorder[6]=7
2nd node   ← inorder[5]=6
3rd node   ← inorder[4]=5
4th node   ← inorder[3]=4
5th node   ← inorder[2]=3
6th node   ← inorder[1]=2
7th node   ← inorder[0]=1
```

Result:

```text
     7
    / \
   6   3
  / \ / \
 5  4 2  1
```

Every parent `>=` its children ✓.

---

## Complexity

- **Time:** `O(n)` — one in-order pass and one pre-order pass, each visiting every node once.
- **Space:** `O(n)` for the `inorder` array, plus `O(h)` recursion stack (tree height `h`, which is `O(log n)` since the tree is complete).

---

## Pattern to Remember

```text
in-order(BST) → sorted array
pre-order(tree) + overwrite from sorted array →
    front-to-back  → min heap
    back-to-front  → max heap
```

### Key Idea

> **A complete tree's pre-order visiting order never changes — so re-populating values in that fixed order from a sorted sequence (ascending or descending) turns a BST into a heap without touching its shape.**
