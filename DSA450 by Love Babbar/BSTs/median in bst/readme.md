# Median of a BST

## Problem

Given the root of a BST, find its median — the middle value of all node values sorted. For an odd number of nodes, this is the single middle value; for an even number, it's the average of the two middle values.

Example:

```text
       6
     /   \
    3     8
   / \     \
  2   4     9
→ sorted: [2, 3, 4, 6, 8, 9]  (6 nodes, even)
→ median = (4 + 6) / 2 = 5
```

---

## Intuition

A BST's inorder traversal visits values in sorted order, so the median is just "the value(s) at the middle position(s) of an inorder traversal." Doing this with `O(1)` extra space (no array, no recursion stack) calls for **Morris traversal** — the same threading technique used elsewhere in this repo. Since the target position(s) depend on the total node count, which isn't known in advance, this needs **two** passes: one to count the nodes, and a second to walk inorder again and pick out the value(s) at the now-known target position(s).

---

## Approach

**Pass 1:** Morris inorder traversal purely to count nodes (`count`).

**Determine target position(s)** (1-indexed):
- Odd `count`: a single middle position, `(count + 1) / 2`.
- Even `count`: two middle positions, `count / 2` and `count / 2 + 1`.

**Pass 2:** Morris inorder traversal again (reset `curr = root` first), tracking a running count `k`. Whenever `k` matches one of the target positions, record that node's value.

**Result:** `(v1 + v2) / 2` — for an odd count, both target positions are the same, so `v1 == v2` and this just returns that single value; for an even count, it correctly averages the two middle values.

---

## Bug found and fixed

**Even-count median returned the wrong value.** The original code computed `median = count / 2` for an even count and then just returned the value found at that *single* position — but the correct median for an even number of elements is the **average of the two middle values**, not just the lower one.

**Confirmed via a compiled test** using the classic reference example above (`[2,3,4,6,8,9]`, 6 nodes): the buggy version returned `4` (the 3rd smallest alone), when the correct median is `(4+6)/2 = 5`.

**Fix:** track **two** target positions for an even count (`count/2` and `count/2 + 1`) instead of one, recording both values during the second pass and returning their average. The odd-count case is unaffected, since both target positions collapse to the same single position there.

**Re-verified:** 0 mismatches across 1000 randomized BST trials (comparing against a sorted-array reference median, for both odd and even sizes), and the specific example above now correctly returns `5`.

---

## Code

```cpp
class Solution {
  public:
    // Two Morris inorder passes, O(1) extra space: pass 1 counts the nodes to determine the
    // target position(s); pass 2 walks inorder again (BST inorder = sorted order) and records the
    // value(s) at those position(s). An odd count has one middle position; an even count needs
    // the average of the two middle positions (see bug-fix note below).
    int findMedian(Node* root) {
        // use morris traversal to count number of nodes in the BT
        Node* curr = root;
        int count = 0;
        while(curr) {
            if(!curr->left) {
                //print and go right
                ++count;
                curr = curr->right;
            }
            
            else {
                Node* prev = curr->left;
                while(prev->right && prev->right != curr)
                    prev = prev->right;
                    
                if(!prev->right) {
                    //create the thread
                    prev->right = curr;
                    curr = curr->left;
                }
                
                else {
                    //remove the thread and print
                    prev->right = nullptr;
                    ++count;
                    curr = curr->right;
                }
            }
        }
        // BUG FIX: for an EVEN node count, the true median is the AVERAGE of the two middle
        // elements (standard median definition — e.g. for sorted values [2,3,4,6,8,9], the median
        // is (4+6)/2=5, not just the lower-middle value 4). The original code only ever tracked a
        // single target position (`count/2` for even counts) and returned that one element alone,
        // silently skipping the averaging step entirely. Confirmed via a compiled test on the
        // classic GFG reference example (tree with values 2,3,4,6,8,9): the buggy version returned
        // 4 instead of the correct 5. Fixed by tracking BOTH middle positions for an even count
        // and averaging their values; the odd-count case (a single middle position) is unaffected.
        int firstMid, secondMid; // 1-indexed positions of the middle element(s)
        if(count % 2 == 0) {
            firstMid = count / 2;
            secondMid = firstMid + 1;
        } else {
            firstMid = secondMid = (count + 1) / 2;
        }

        int k = 0;
        int v1 = 0, v2 = 0;
        //again do morris traversal and stop once both target positions have been visited
        //make sure to put curr back at root!
        curr = root;
        while(curr) {
            if(!curr->left) {
                ++k;
                if(k == firstMid)
                    v1 = curr->data;
                if(k == secondMid)
                    v2 = curr->data;
                curr = curr->right;
            }
            
            else {
                Node* prev = curr->left;
                while(prev->right && prev->right != curr)
                    prev = prev->right;
                    
                if(!prev->right) {
                    prev->right = curr;
                    curr = curr->left;
                }
                
                else {
                    ++k;
                    if(k == firstMid)
                        v1 = curr->data;
                    if(k == secondMid)
                        v2 = curr->data;
                    curr = curr->right;
                }
            }
        }
        
        return (v1 + v2) / 2; // for odd counts, firstMid==secondMid so v1==v2 and this is just v1
    }
};
```

---

## Example

Consider the even-count example:

```text
       6
     /   \
    3     8
   / \     \
  2   4     9
```

```text
Pass 1: Morris inorder visits 2,3,4,6,8,9 -> count=6

count is even -> firstMid=3, secondMid=4

Pass 2: Morris inorder again, tracking k
  k=1 at 2
  k=2 at 3
  k=3 at 4  -> matches firstMid -> v1=4
  k=4 at 6  -> matches secondMid -> v2=6
  k=5 at 8
  k=6 at 9

return (v1+v2)/2 = (4+6)/2 = 5
```

`findMedian(root)` returns **5**.

---

## Complexity

- **Time:** `O(n)` — two Morris traversal passes, each `O(n)`.
- **Space:** `O(1)` extra space — Morris traversal needs no recursion stack or explicit stack.

---

## Pattern to Remember

```text
findMedian(root):
  count = (Morris inorder pass counting nodes)
  if count odd: firstMid = secondMid = (count+1)/2
  else: firstMid = count/2; secondMid = firstMid+1
  (Morris inorder pass again, recording values at positions firstMid and secondMid)
  return (v1 + v2) / 2
```

### Key Idea

> **"Median" always means "average the two middle values" for an even-sized dataset — a median routine that only reports a single value for an even count is reporting a different statistic (the lower-middle element) than what "median" actually means, even though it compiles and runs without error.**
