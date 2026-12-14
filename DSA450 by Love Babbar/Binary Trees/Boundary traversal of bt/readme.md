# Boundary Traversal of a Binary Tree

## Problem

Given the root of a binary tree, return its **boundary traversal**: the root, followed by the left boundary (top to bottom, excluding leaves), followed by all leaves (left to right), followed by the right boundary (bottom to top, excluding leaves).

Example:

```text
          1
        /   \
       2     3
      / \   / \
     4   5 6   7
        / \     \
       8   9     10

→ boundary = [1, 2, 4, 8, 9, 6, 10, 7, 3]
  (root 1; left boundary [2]; leaves left->right [4,8,9,6,10]; right boundary bottom->top [7,3])
```

---

## Intuition

The boundary naturally splits into three independent, non-overlapping pieces, each collected with its own simple traversal:

1. **Left boundary** — every non-leaf node on the leftmost path, top to bottom.
2. **Leaves** — every leaf in the tree, collected left to right (a plain DFS already visits leaves in the right order).
3. **Right boundary** — every non-leaf node on the rightmost path, but needed bottom to top, so it's collected top-down and then reversed.

Since each helper only ever adds **non-leaf** nodes except the leaf-collector, no node is ever counted twice — the two boundary walks skip leaves (they'll be picked up by the leaf pass instead), and the leaf pass only picks up leaves.

---

## Approach

**`boundaryTraversal(root)`**:
1. Edge cases: empty tree → `{}`; a single leaf root → `{root->data}` (root is its own boundary and its own leaf — collecting it separately avoids it being added twice by the pieces below).
2. Push `root->data`, then append, in order: `leftView(root->left)`, `leafView(root)`, and `reverse(rightView(root->right))`.

**`leftView(root, ans)`** — walks down from `root`, always preferring the left child and falling back to the right child only when there's no left child (this correctly traces the boundary even where it has to jut rightward around a missing left child). Skips leaves at each step (`isLeaf` check) since `leafView` already covers them.

**`leafView(root, ans)`** — a plain left-to-right DFS over the *whole* tree, pushing a node only if it's a leaf. DFS order naturally matches left-to-right leaf order.

**`rightView(root, ans)`** — mirror image of `leftView`: walks down always preferring the right child, falling back to the left child otherwise. Collected top-to-bottom, then reversed by the caller to get the required bottom-to-top order.

---

## Code

```cpp
class Solution {
  public:
    // Boundary = root + left boundary (top->bottom, non-leaf) + all leaves (left->right) +
    // right boundary (bottom->top, non-leaf). Each of the 3 helpers below only ever adds NON-LEAF
    // nodes except leafView, so no node is ever double-counted between them.
    vector<int> boundaryTraversal(Node *root) {
        if(!root)
            return {};
        if(isLeaf(root))
            return {root->data};
            
        vector<int> ans;
        ans.push_back(root->data);
        
        // all left nodes, except leaf nodes (left view of bt)
        leftView(root->left, ans);
        
        //all leaf nodes
        leafView(root, ans);
        
        //all right nodes, except root (so dont send it), in reverse
        vector<int> right;
        rightView(root->right, right);
        reverse(right.begin(), right.end());
        
        //copy all values into ans vector
        for(int el : right)
            ans.push_back(el);
        
        return ans;
        
    }
    
    bool isLeaf(Node* root) {
        return root->left == nullptr && root->right == nullptr;
    }
    
    // Walks down from `root` always preferring the left child, falling back to the right child
    // only when there's no left child — this is what correctly traces the left boundary even on a
    // path that has to jut rightward around a missing left child, rather than only walking
    // node->left->left->... which would miss nodes. Leaves are skipped (isLeaf check) since
    // leafView already collects every leaf, left-to-right, in the correct overall position.
    void leftView(Node* root, vector<int> &ans) {
        //return for null and leaf nodes
        if(!root)
            return;
        //left view doesnt necessarily mean left boundary
        Node* curr = root;
        while(curr) {
            if(!isLeaf(curr))
                ans.push_back(curr->data);
            if(curr->left)
                curr = curr->left;
            else
                curr = curr->right;
        }
    }
    
    // Standard left-to-right DFS over the WHOLE tree, collecting only leaves — this naturally
    // produces leaves in left-to-right order regardless of how deep or unbalanced the tree is.
    void leafView(Node* root, vector<int> &ans) {
        //return for null and leaf nodes
        if(!root)
            return;
            
        if(isLeaf(root))
            ans.push_back(root->data);
            
        leafView(root->left, ans);
        leafView(root->right, ans);
    }
    
    // Mirror of leftView: walks down always preferring the right child. Collected top->bottom here,
    // then reversed by the caller to get the required bottom->top order for the right boundary.
    void rightView(Node* root, vector<int> &ans) {
        //return for null and leaf nodes
        if(!root)
            return;
            
        Node* curr = root;
        while(curr) {
            if(!isLeaf(curr))
                ans.push_back(curr->data);
            if(curr->right)
                curr = curr->right;
            else
                curr = curr->left;
       }
    }
};
```

---

## Example

Consider:

```text
          1
        /   \
       2     3
      / \   / \
     4   5 6   7
        / \     \
       8   9     10
```

```text
ans starts: [1]

leftView(2): curr=2, not leaf (has children 4,5) -> push 2
             curr=curr->left=4, isLeaf(4)=true -> skip
             curr->left is null -> curr=curr->right=null -> loop ends
  ans: [1, 2]

leafView(root): DFS left-to-right, pushing only leaves
  visits: 1 -> 2 -> 4(leaf, push) -> 5 -> 8(leaf, push) -> 9(leaf, push)
          -> 3 -> 6(leaf, push) -> 7 -> 10(leaf, push)
  ans: [1, 2, 4, 8, 9, 6, 10]

rightView(3): curr=3, not leaf (has children 6,7) -> push 3
              curr=curr->right=7, not leaf (has right child 10) -> push 7
              curr=curr->right=10, isLeaf(10)=true -> skip
              curr->right null, curr->left null -> curr=null -> loop ends
  right (before reverse): [3, 7]
  reversed: [7, 3]
  ans: [1, 2, 4, 8, 9, 6, 10, 7, 3]
```

Final result: **`[1, 2, 4, 8, 9, 6, 10, 7, 3]`**

---

## Complexity

- **Time:** `O(n)` — `leftView`/`rightView` each walk one root-to-boundary path (`O(h)`), `leafView` visits every node once (`O(n)`); dominated by the `O(n)` leaf pass.
- **Space:** `O(h)` recursion stack for `leafView`, plus `O(n)` for the output vector.

---

## Pattern to Remember

```text
boundaryTraversal(root):
  root == null: []
  root is leaf: [root.data]
  ans = [root.data]
  ans += leftView(root.left)      (non-leaf nodes, top->bottom, prefer-left walk)
  ans += leafView(root)           (every leaf, left->right DFS)
  ans += reverse(rightView(root.right))  (non-leaf nodes, prefer-right walk, then reversed)
```

### Key Idea

> **Boundary traversal looks intimidating as one combined problem, but it decomposes cleanly into three independent single-direction walks (left boundary, leaves, right boundary) that never overlap as long as the two boundary walks explicitly skip leaves and let the dedicated leaf pass handle them — complexity falls out once the problem is split along those natural seams.**
