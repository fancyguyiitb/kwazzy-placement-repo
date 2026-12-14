# Lowest Common Ancestor in a Binary Tree

## Problem

Given the root of a binary tree and two values `n1`, `n2` known to exist in the tree, find their **Lowest Common Ancestor (LCA)** — the deepest node that has both `n1` and `n2` as descendants (a node is considered a descendant of itself).

Example:

```text
        1
       / \
      2   3
     / \
    4   5
→ lca(4, 5) = 2
→ lca(4, 3) = 1
→ lca(4, 2) = 2   (2 is its own ancestor)
```

---

## Intuition

Search both subtrees for `n1` and `n2`. Whichever node is the first to have **both** targets show up — one from its left search, one from its right — is the point where their paths diverge, making it the LCA. If a node itself *is* one of the targets, it reports itself immediately without searching further down (an ancestor counts as its own descendant for LCA purposes).

---

## Approach

**`lca(root, n1, n2)`**, post-order:

1. Base case: `root == nullptr` → `nullptr` (target not found down this path).
2. If `root->data` is `n1` or `n2`, return `root` immediately — no need to look further down this subtree.
3. Recurse: `leftLCA = lca(root->left, n1, n2)`, `rightLCA = lca(root->right, n1, n2)`.
4. Combine results:
   - Both sides found something (`leftLCA && rightLCA`) → the two targets are split across this node's subtrees, so **this node is the LCA** — return `root`.
   - Only one side found something → pass that result up unchanged (the LCA must be higher up, or that result IS the LCA if it's an ancestor of the other target too).
   - Neither side found anything → return `nullptr`.

---

## Code

```cpp
class Solution {
    public:
        // Assumes both n1 and n2 exist somewhere in the tree. Post-order search: recurse into
        // both subtrees first, then decide what this node reports upward based on what came back.
        Node* lca(Node* root, int n1, int n2) {
            if(!root)
                return nullptr;

            // If the current node IS one of the targets, it reports itself upward — even if the
            // other target lives somewhere in its own subtree, this node is still the LCA (an
            // ancestor is considered its own descendant for LCA purposes)
            if(root->data == n1 || root->data == n2)
                return root;

            Node* leftLCA = lca(root->left, n1, n2);
            Node* rightLCA = lca(root->right, n1, n2);

            // Found a target on BOTH sides -> this node is where their paths split, i.e. the LCA
            if(leftLCA && rightLCA)
                return root;
            // Both targets (or the only one found so far) are on one side -> just pass that result up
            if(!leftLCA && rightLCA)
                return rightLCA;
            if(leftLCA && !rightLCA)
                return leftLCA;
            // Neither subtree contains either target
            return nullptr;
        }
};
```

---

## Example

Consider `lca(root, 4, 5)` on:

```text
        1
       / \
      2   3
     / \
    4   5
```

```text
lca(4): root->data==4==n1 -> return node 4
lca(5): root->data==5==n2 -> return node 5

lca(2): leftLCA=lca(4)=node4, rightLCA=lca(5)=node5
        both non-null -> return node 2   (this IS the LCA)

lca(3): leftLCA=lca(null)=null, rightLCA=lca(null)=null -> return null

lca(1): leftLCA=lca(2)=node2, rightLCA=lca(3)=null
        only leftLCA non-null -> return node 2   (pass it up unchanged)
```

`lca(root, 4, 5)` returns **node 2**.

Now `lca(root, 4, 3)`:

```text
lca(4): returns node 4
lca(5): root->data=5, not a target -> leftLCA=rightLCA=null -> returns null
lca(2): leftLCA=node4, rightLCA=null -> only left found -> returns node 4

lca(3): root->data==3==n2 -> returns node 3

lca(1): leftLCA=lca(2)=node4, rightLCA=lca(3)=node3
        both non-null -> return node 1   (this IS the LCA)
```

`lca(root, 4, 3)` returns **node 1**.

---

## Complexity

- **Time:** `O(n)` — single post-order pass, every node visited once in the worst case.
- **Space:** `O(h)` recursion stack, where `h` is the tree's height.

---

## Pattern to Remember

```text
lca(node, n1, n2):
  node == null: null
  node.data in {n1, n2}: return node
  left = lca(node.left, n1, n2); right = lca(node.right, n1, n2)
  left && right: return node        (targets split across both sides -> this node is the LCA)
  left && !right: return left
  !left && right: return right
  return null
```

### Key Idea

> **The LCA is the unique node where a search for two targets "splits" — found on both sides simultaneously — so a single post-order pass that lets each node report up whatever it finds below it (itself, a child's result, or nothing) locates that split point without ever needing to track full root-to-node paths.**
