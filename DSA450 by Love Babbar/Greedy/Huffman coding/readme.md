# Huffman Coding

## Problem

Given a string of distinct characters and their frequencies, build a Huffman code for each character — a variable-length binary prefix code where no code is a prefix of another — minimizing the total encoded length.

Example:

```text
s = "abcdef"
f = [5, 9, 12, 13, 16, 45]
→ a:1100  b:1101  c:100  d:101  e:111  f:0
(total weighted bits = 224 — the most frequent character 'f' gets the shortest code)
```

---

## Intuition

Build a binary tree bottom-up, greedily: repeatedly take the two **least frequent** remaining nodes and merge them into a new internal node (whose frequency is their sum), until only one node — the root — remains. Since the least frequent nodes get merged earliest, they end up deepest in the tree, giving them the longest codes; the most frequent characters end up shallowest, giving them the shortest codes. Once the tree is built, each character's code is simply the path from the root to its leaf (`0` for every left turn, `1` for every right turn).

---

## Approach

**`huffmanCodes(s, f)`**:
1. Push every character as a leaf `Node(ch, freq)` into a min-heap (ordered by frequency).
2. While more than one node remains: pop the two smallest, merge them into a new internal node (`freq = left->freq + right->freq`, character `'$'` as a placeholder since internal nodes don't represent a real character), push the merged node back.
3. The single remaining node is the Huffman tree's root. Traverse it to build a `char -> code` map.
4. Look up each character of `s` in that map, in order, to produce the final `codes` vector.

**`traverse(root, code, codeMap)`** — root-to-leaf walk: at a leaf, record the accumulated `code` string for that character; otherwise recurse left with `code + "0"` and right with `code + "1"`.

---

## Bug found and fixed

**`traverse`'s recursive calls referenced `codes` instead of `codeMap`.** `codes` isn't even a parameter of `traverse` — it's a local variable declared in the *caller*, `huffmanCodes`, and isn't visible inside `traverse`'s own scope at all. This is a straight compile error (`'codes' was not declared in this scope; did you mean 'code'?`).

**Fix:** changed both recursive calls to pass `codeMap` (the map actually being built) instead of `codes`.

**Re-verified** after the fix using the classic reference example above: the resulting codes are prefix-free (verified programmatically — no code is a prefix of another), and the total weighted encoded length (`sum of freq[i] * code_length[i]`) comes out to exactly `224`, matching the well-known expected result for this example.

---

## Code

```cpp
struct Node {
    char ch;
    int freq;
    Node *left, *right;

    Node(char c, int f) {
        ch = c;
        freq = f;
        left = right = nullptr;
    }
};

class Solution {
  public:
    struct compare {
        bool operator()(Node* a, Node* b) {
            return a->freq > b->freq; // min-heap based on frequency
        }
    };
    // Greedy construction of a Huffman tree: repeatedly merge the two LEAST frequent nodes into
    // a new internal node (frequency = their sum), until only one node (the root) remains.
    // Always merging the two smallest ensures the least-frequent characters end up deepest in
    // the tree (longest codes) and the most-frequent end up shallowest (shortest codes) — this
    // greedy strategy is what makes the resulting prefix code provably optimal (minimizes total
    // encoded length).
    vector<string> huffmanCodes(string &s, vector<int> f) {
        priority_queue<Node*, vector<Node*>, compare> pq;

        for(int i = 0; i < s.size(); i++) {
            pq.push(new Node(s[i], f[i]));
        }

        while(pq.size() > 1) {
            Node* left = pq.top(); pq.pop();
            Node* right = pq.top(); pq.pop();

            Node* newNode = new Node('$', left->freq + right->freq); // create a new internal node, character is not important, so we can use a placeholder like '$'
            newNode->left = left;
            newNode->right = right;

            pq.push(newNode);
        }

        vector<string> codes;
        unordered_map<char, string> codeMap;
        traverse(pq.top(), "", codeMap);

        for(char c : s) {
            codes.push_back(codeMap[c]); //return the codes in the order of characters in the input string
        }

        return codes;
    }

    // Walks the Huffman tree root-to-leaf, building each character's binary code as a sequence
    // of "0" (go left) / "1" (go right) decisions — a character's code is exactly the path from
    // the root to its leaf, so more frequent characters (merged in later, ending up shallower)
    // naturally get shorter codes.
    void traverse(Node* root, string code, unordered_map<char, string> &codeMap) {
        // if(!root)
        //     return;

        if(!root->left && !root->right) { // leaf node
            codeMap[root->ch] = code;
            return;
        }

        // BUG FIX: these referenced `codes` — which isn't even a parameter of this function,
        // only `codeMap` is (`codes` is a local variable in the CALLER, huffmanCodes, and isn't
        // visible here) — a compile error ("'codes' was not declared in this scope"). Should be
        // `codeMap`, the map being built up by this traversal.
        traverse(root->left, code + "0", codeMap);
        traverse(root->right, code + "1", codeMap);
    }
};
```

---

## Example

Consider `s = "abcdef"`, `f = [5, 9, 12, 13, 16, 45]`:

```text
Initial heap (by freq): a:5, b:9, c:12, d:13, e:16, f:45

Merge a(5)+b(9) -> internal(14)[a,b]; heap (by freq): c:12, internal(14), d:13, e:16, f:45

Merge c(12)+d(13) -> internal(25)[c,d]; heap (by freq): internal(14), e:16, internal(25), f:45

Merge internal(14)[a,b] + e(16) -> internal(30)[ab,e]; heap: internal(25)[c,d], internal(30)[ab,e], f:45

Merge internal(25)[c,d] + internal(30)[ab,e] -> internal(55); heap: f:45, internal(55)

Merge f(45) + internal(55) -> root(100)

Final tree (root) has f as one child (shallow, short code), and the ab-e-cd cluster as the
other, nested deeper.

Traversing root-to-leaf: f gets code "0" (single left turn from root);
a, b, c, d, e each require multiple turns on the right side, getting longer codes.
```

Resulting codes (for this exact merge order): `a:1100 b:1101 c:100 d:101 e:111 f:0` — matching the "Problem" section's example, with total weighted length `5*4 + 9*4 + 12*3 + 13*3 + 16*3 + 45*1 = 224`.

---

## Complexity

- **Time:** `O(n log n)` — each of the `n-1` merges does `O(log n)` heap push/pop; the final traversal is `O(n)`.
- **Space:** `O(n)` for the tree nodes and the code map.

---

## Pattern to Remember

```text
huffmanCodes(chars, freqs):
  pq = min-heap of leaf nodes, ordered by freq
  while pq.size() > 1:
    a = pq.pop(); b = pq.pop()   (two smallest)
    merged = Node(freq = a.freq + b.freq, left = a, right = b)
    pq.push(merged)
  root = pq.top()
  codeMap = {}
  traverse(root, "", codeMap):
    if leaf: codeMap[node.ch] = accumulated code; return
    traverse(node.left, code + "0", codeMap)
    traverse(node.right, code + "1", codeMap)
```

### Key Idea

> **Always merging the two least-frequent nodes first is what guarantees frequent characters end up near the root (short codes) and rare characters end up deep (long codes) — this greedy, bottom-up tree-building strategy is provably optimal for minimizing total encoded length among all prefix codes.**
