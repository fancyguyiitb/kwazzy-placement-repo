#include <bits/stdc++.h>
using namespace std;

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