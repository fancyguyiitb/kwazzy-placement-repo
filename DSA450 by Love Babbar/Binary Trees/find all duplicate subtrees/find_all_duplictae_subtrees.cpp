#include <bits/stdc++.h>
using namespace std;

/* Structure of a Tree Node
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
    // Unlike "Duplicate Subtree Check" (which ignores single-node/leaf duplicates), THIS variant
    // counts a repeated leaf value as a duplicate too — matching LeetCode 652's definition, where
    // "same structure, same values" applies even to single-node subtrees.
    vector<Node*> printAllDups(Node* root) {
        // serialise all BTs and store in hashmap
        vector<Node*> ans;
        unordered_map<string, int> freq;
        solve(ans, freq, root);
        return ans;

    }

    // Post-order: serialize each subtree (structure + values) into a string, and collect exactly
    // ONE representative node per serialization the moment its count first reaches 2 — later
    // occurrences of the same serialization increment freq further but are correctly skipped
    // (freq[curr] becomes 3, 4, ... which never equals 2 again), so each distinct duplicated
    // subtree appears in `ans` exactly once regardless of how many times it actually repeats.
    string solve(vector<Node*> &ans, unordered_map<string, int> &freq, Node* root) {
        if(!root)
            return "#";

        //left and right recusive calls
        string left = solve(ans, freq, root->left);
        string right = solve(ans, freq, root->right);
        //we use to_string function to convert int to string, must use commas to uniquely show a BT
        string curr = to_string(root->data) + "," + left + "," + right;

        freq[curr]++;
        if(freq[curr] == 2)
            ans.push_back(root);

        return curr;
    }
};