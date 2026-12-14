#include <bits/stdc++.h>
using namespace std;

/* Definition for Node
class Node {
public:
    int data;
    Node* left;
    Node* right;

    Node(int val) {
        data = val;
        left = right = nullptr;
    }
};
*/

class Solution {
  public:
    // Format: "value(leftSubtreeString)(rightSubtreeString)", where either or both of the
    // parenthesized groups may be omitted (a leaf is just its number, e.g. "5").
    Node *treeFromString(string &s) {
        if(s.size() == 0)
            return nullptr;

        int idx = 0;
        return solve(s, idx);
    }

    Node* solve(string &s, int &idx) {
        if(idx >= s.size() || s[idx] == ')')
            return nullptr;

        int num = 0;
        while(idx < s.size() && isdigit(s[idx])) {
            num  = num * 10 + (s[idx] - '0');
            idx++;
        }

        //create a new node with the parsed number
        Node* root = new Node(num);

        // BUG FIX: both of these were originally `while` loops instead of `if`. A node has AT
        // MOST one "(...)" group for its left child, immediately followed by at most one more
        // "(...)" group for its right child — never two groups in a row for the same side. Using
        // `while` here meant that after consuming the left child's "(...)" group, the loop
        // immediately re-checked the condition, saw the RIGHT child's "(" right afterward, and
        // mistakenly consumed that as a SECOND "left" child — overwriting root->left and leaving
        // root->right unset entirely. Confirmed via a compiled test on "4(2(3)(1))(6(5))": the
        // buggy version produced root->left=6 (the right child's value!) and root->right=NULL,
        // completely losing the actual left subtree "2(3)(1)".
        if(idx < s.size() && s[idx] == '(') {
            idx++; // skip the '('
            root->left = solve(s, idx); // recursively build the left subtree
            ++idx; // skip the ')'
        }

        if(idx < s.size() && s[idx] == '(') {
            ++idx; // skip the '('
            root->right = solve(s, idx); // recursively build the right subtree
            ++idx; // skip the ')'
        }

        return root;
    }
};