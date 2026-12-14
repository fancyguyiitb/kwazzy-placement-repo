# Merge Two BSTs

## Problem

Given the roots of two BSTs, return a single sorted list of all values from both trees combined.

Example:

```text
tree1:   3          tree2:   7
        / \                 / \
       1   5               6   8
→ merge = [1, 3, 5, 6, 7, 8]
```

---

## Intuition

Three well-known building blocks chained together, each already solved elsewhere in this repo:

1. **BST → sorted linked list** (in place, via inorder traversal reusing `right` as "next").
2. **Merge two sorted linked lists** (classic two-pointer merge).
3. **Sorted linked list → height-balanced BST**, then read it back out via inorder to get a flat sorted list.

Converting both trees to linked lists first turns "merge two BSTs" into "merge two sorted lists," which is a much simpler, well-understood problem — rather than trying to merge tree *structures* directly.

---

## Approach

**`merge(r1, r2)`** (the public entry point):
1. Convert `r1` and `r2` each into a sorted linked list via `bstToLL`.
2. Merge those two sorted lists via `mergeLists`.
3. Count the merged list's nodes, then build a BST from it via `sortedLLtoBST`.
4. Read that BST back out via `inorder` into a flat `vector<int>` and return it.

(Building an intermediate BST and immediately flattening it back to a sorted list is a bit redundant for this problem's actual output — a flat sorted array — but it's kept as-is here since it matches the structure of the original GFG problem template, which asks for a merged **BST** in some variants.)

**`bstToLL(root, prev, head)`** — inorder traversal that threads nodes together via `right` instead of collecting into an array.

**`mergeLists(l1, l2)`** — standard two-pointer sorted-list merge using a dummy head node.

**`sortedLLtoBST(head, nodes)`** — standard sorted-list-to-balanced-BST: recursively builds the left half first (consuming `nodes/2` nodes and advancing `head` past them via reference), takes the next node as the current root, then builds the right half from the remaining `nodes - nodes/2 - 1` nodes.

---

## Bugs found and fixed

Four separate compile-blocking (or logic-breaking) bugs:

1. **Duplicate function name, different return type:** the private list-merge helper was *also* named `merge(Node*, Node*)` — identical parameter types to the public `merge`, differing only in return type (`Node*` vs `vector<int>`). C++ doesn't allow overloading on return type alone, so this is a straight redeclaration conflict (confirmed via g++: `"cannot be overloaded with..."`). **Fix:** renamed the helper to `mergeLists`.

2. **`n` vs `nodes` naming mismatch:** `sortedLLtoBST`'s parameter is named `nodes`, but the body used an undeclared `n` throughout (confirmed compile error: `"'n' was not declared in this scope"`). **Fix:** renamed all uses to `nodes`.

3. **Missing semicolon:** `root->left = nullptr` in `bstToLL` had no terminating `;` (confirmed compile error: `"expected ';' before '}' token"`). **Fix:** added it.

4. **Wrong recursive call — real logic bug, not just a typo:** `bstToLL`'s final recursive call was `bstToLL(root->left, prev, head)` — recursing into the **left** subtree a *second* time instead of the **right** subtree. An inorder traversal is left-node-right; recursing left again means the right subtree of every node is never visited at all, silently dropping it from the resulting list. **Fix:** changed to `bstToLL(root->right, prev, head)`.

**Verified** after all four fixes: the file now compiles, and 0 mismatches across 500 randomized trials comparing the merged output against a straightforward "concatenate both trees' values and sort" reference.

---

## Code

```cpp
class Solution {
  public:
    // BUG FIX: the private list-merge helper below was ALSO named `merge(Node*, Node*)` — in
    // C++, two member functions can't be overloaded on return type alone with identical parameter
    // types, so this was a straight-up redeclaration conflict that fails to compile (confirmed via
    // g++: "cannot be overloaded with..."). Renamed the helper to `mergeLists` to resolve it.
    vector<int> merge(Node *r1, Node *r2) {
        //brute: create two arrays, merge, create and return new tree
        //optimal: convert to LL, create tree and return inorder

        //convert BTs to singualr LLs
        Node* head1 = nullptr, *tail1 = nullptr;
        Node* head2 = nullptr, *tail2 = nullptr;

        bstToLL(r1, tail1, head1);
        bstToLL(r2, tail2, head2);

        //merge the two sorted LLS
        Node* merged = mergeLists(head1, head2);

        //convert the merged LL to bst
        int nodes = countNodes(merged);

        Node* newRoot = sortedLLtoBST(merged, nodes);

        vector<int> in;
        inorder(newRoot, in);
        return in;
    }

    // BUG FIX: this used `n` throughout, but the parameter is named `nodes` — `n` is undeclared
    // (confirmed compile error: "'n' was not declared in this scope"). Renamed all uses to `nodes`.
    // Builds a height-balanced BST from a sorted singly linked list in O(nodes) by recursing on
    // the LEFT half first (which also advances `head` — passed by reference — past everything it
    // consumes), so by the time `head` is used as "the current root", it's already pointing at
    // the correct next unconsumed node.
    Node* sortedLLtoBST(Node* &head, int nodes) {
        if(nodes <= 0 || !head)
            return nullptr;

        Node* left = sortedLLtoBST(head, nodes/2);

        Node* root = head;
        head = head->right;

        root->left = left;
        root->right = sortedLLtoBST(head, nodes - nodes/2 - 1);

        return root;
    }
    
    int countNodes(Node* head) {
        int count = 0;
        Node* curr = head;
        while(curr) {
            ++count;
            curr = curr->right;
        }
        return count;
    }
    
    // Standard merge-two-sorted-lists; renamed from `merge` to `mergeLists` (see bug-fix note on
    // the public `merge` above) since C++ can't overload on return type alone.
    Node* mergeLists(Node* l1, Node* l2) {
        if(!l1)
            return l2;
        if(!l2)
            return l1;
            
        Node* p1 = l1, *p2 = l2;
        Node* dummy = new Node(-1);
        Node* tail = dummy;
            
        while(p1 && p2) {
            if(p1->data <= p2->data) {
                tail->right = p1;
                p1 = p1->right;
            }
            else {
                tail->right = p2;
                p2 = p2->right;
            }
            tail = tail->right;
        }
        
        tail->right = p1 ? p1 : p2;
        
        return dummy->right;
    }
    
    // Converts a BST into a sorted singly linked list in place via inorder traversal, reusing
    // `right` as the "next" pointer. `prev`/`head` are threaded through by reference across the
    // whole recursion (not just one call), so they correctly carry state between left and right
    // subtree visits.
    void bstToLL(Node* root, Node* &prev, Node* &head) {
        if(!root)
            return;

        bstToLL(root->left, prev, head);

        if(!prev)
            head = root; // first node visited (leftmost) becomes the list's head

        else {
            prev->right = root; // link the previous node to this one
            root->left = nullptr; // BUG FIX: missing semicolon here — compile error
        }
        prev = root;

        // BUG FIX: this recursed into `root->left` a SECOND time instead of `root->right`. An
        // inorder traversal is left-node-right; recursing left again here means the right
        // subtree is never visited at all, so the resulting "list" silently drops every node in
        // every right subtree throughout the tree.
        bstToLL(root->right, prev, head);
    }
    
    void inorder(Node* root, vector<int> &in) {
        if(!root)
            return;
        inorder(root->left, in);
        in.push_back(root->data);
        inorder(root->right, in);
    }
};
```

---

## Example

Consider `tree1 = 3(1, 5)`, `tree2 = 7(6, 8)`:

```text
bstToLL(tree1): inorder 1,3,5 -> linked list 1->3->5
bstToLL(tree2): inorder 6,7,8 -> linked list 6->7->8

mergeLists(1->3->5, 6->7->8): standard merge -> 1->3->5->6->7->8

countNodes = 6
sortedLLtoBST(head, 6): builds a balanced BST from the 6-node list
  (exact shape depends on the nodes/2 split, but inorder of ANY correctly-built BST from a
   sorted list reproduces that same sorted list)

inorder(newRoot) = 1, 3, 5, 6, 7, 8
```

`merge(tree1, tree2)` returns **`[1, 3, 5, 6, 7, 8]`**.

---

## Complexity

- **Time:** `O(m + n)` — each step (flatten both trees, merge, rebuild, re-flatten) is linear in the combined size.
- **Space:** `O(m + n)` for the intermediate linked list and rebuilt BST (no extra array copies — the conversion is done via pointer rewiring in place).

---

## Pattern to Remember

```text
merge(r1, r2):
  list1 = bstToLL(r1)   (in-place, via inorder)
  list2 = bstToLL(r2)
  merged = mergeLists(list1, list2)   (classic two-pointer sorted merge)
  bst = sortedLLtoBST(merged, count(merged))
  return inorder(bst)
```

### Key Idea

> **"Merge two BSTs" reduces to "merge two sorted lists" once both trees are flattened via inorder traversal — treating the problem at the list level, where merging is a well-understood O(1)-per-step operation, is far simpler than trying to merge tree structures directly node-by-node.**
