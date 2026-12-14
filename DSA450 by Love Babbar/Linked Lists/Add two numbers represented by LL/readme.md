# Add Two Numbers Represented by Linked Lists

## Problem

Given two linked lists, each representing a non-negative integer with digits stored **most-significant-digit first**, compute their sum and return it as a linked list in the same format (no leading zeros, except a single `0` node representing the value zero itself).

Examples:

```text
list1 = 1 -> 2 -> 3   (123)
list2 = 4 -> 5 -> 6   (456)
→ 5 -> 7 -> 9          (579)
```

---

## Intuition

Elementary-school addition works from the **least significant digit** outward, carrying into the next position — but the lists are given most-significant-digit **first**. The fix: **reverse both input lists** first, so traversal order matches the order addition needs to happen in. Build the result digit-by-digit (also naturally coming out least-significant-first), then **reverse the result** once more to restore the normal most-significant-first representation. Finally, strip any leading zeros that addition might produce (e.g. from leading zeros already present in the inputs).

---

## Approach

**`addTwoLists(head1, head2)`:**

1. Reverse both input lists, so traversal starts from the ones digit.
2. Two pointers `p1`, `p2` walk the reversed lists; `carry` tracks the running carry.
3. While either pointer is still valid, or there's a leftover `carry`:
   - Start `sum = carry`.
   - If `p1` exists, add its digit and advance `p1`; same for `p2`.
   - `res = sum % 10` (this digit), `carry = sum / 10` (carried into the next position).
   - Append `res` to the result (via a dummy head + `tail` pointer).
4. The result built so far is least-significant-first (digits were appended in the order they were computed) — **reverse it** to restore most-significant-first order.
5. Strip leading zeros via `removeLeadingZeros`.

**`removeLeadingZeros(head)`:** advances past leading `0` nodes, but stops once only **one** node remains — even if that last node's value is `0`. This is what correctly preserves a lone `0` result (e.g. `0 + 0 = 0`) instead of stripping the list down to nothing.

**`reverse(head)`:** standard recursive singly-linked-list reversal.

---

## Code

```cpp
class Solution {
  public:
    Node *reverse(Node* head) {
        if(!head || !head->next)
            return head;
            
        Node* revHead = reverse(head->next);
        Node* front = head->next;
        front->next = head;
        head->next = nullptr;
        
        return revHead;
    }
    
    Node* removeLeadingZeros(Node* head) {
        //no leading zeros base case, but ignore where 0 itself is the answer
        // the `head->next` check is what preserves a lone 0 node: once only one node remains, the
        // loop stops even if that node's value is 0, instead of stripping the list down to nothing
        while(head && head->next && head->data == 0)
            head = head->next;
            
        return head;
    }
    
    // Lists are given most-significant-digit first — addition naturally works from the LEAST
    // significant digit instead, so reverse both inputs first to process them in that order.
    Node* addTwoLists(Node* head1, Node* head2) {
        //reverse the lists
        head1 = reverse(head1);
        head2 = reverse(head2);
        
        Node* p1 = head1, *p2 = head2;
        int carry = 0;
        Node* dummy = new Node(-1);
        Node* tail = dummy;
        
       while(p1 || p2 || carry) {
            int sum = carry;
            if(p1) {
                sum += p1->data;
                p1 = p1->next;
            }
            if(p2) {
                sum += p2->data;
                p2 = p2->next;
            }
            
            int res = sum % 10;
            carry = sum / 10;
            
            tail->next = new Node(res);
            tail = tail->next;
        }
        
        //reverse the list before returning
        // digits were appended least-significant-first (since that's the order they were computed
        // in), so the result built so far reads backwards — reverse it once more to restore the
        // normal most-significant-digit-first representation
        Node* result = reverse(dummy->next);
        
        result = removeLeadingZeros(result);
        
        return result;
    }
};
```

---

## Example

Consider `list1 = 9 -> 9` (`99`), `list2 = 1` (`1`), expecting `100`:

```text
reverse(list1) = 9 -> 9 (unchanged, both digits same)
reverse(list2) = 1 (single node, unchanged)

p1=9(ones),p2=1: sum=0+9+1=10 -> res=0,carry=1 -> append 0
p1=9(tens),p2=null: sum=1+9=10 -> res=0,carry=1 -> append 0
p1=null,p2=null,carry=1: sum=1 -> res=1,carry=0 -> append 1

dummy list (least-significant-first): 0 -> 0 -> 1
reverse -> 1 -> 0 -> 0   (most-significant-first: "100")

removeLeadingZeros(1->0->0): head->data=1 != 0 -> nothing stripped
```

`addTwoLists` returns **`1 -> 0 -> 0`** (`100`).

---

## Complexity

- **Time:** `O(n + m)` — reversing both inputs is `O(n)` + `O(m)`, the addition loop is `O(max(n,m))`, reversing the result is `O(max(n,m))`, and stripping zeros is `O(max(n,m))` worst case.
- **Space:** `O(max(n,m))` for the newly-created result nodes (input lists are reversed in place, not copied).

---

## Pattern to Remember

```text
reverse(list1); reverse(list2)
walk both reversed lists together, carrying as you go, appending each digit
reverse(result)
strip leading zeros (but keep at least one node, even if it's 0)
```

### Key Idea

> **When an operation's natural processing order (least-significant digit first) conflicts with the data's given order (most-significant first), reversing first — and reversing the result back afterward — is often simpler than trying to process in the "wrong" direction with extra bookkeeping (like recursion depth tracking or an auxiliary stack).**
