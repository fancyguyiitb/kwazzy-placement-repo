#include <bits/stdc++.h>
using namespace std;

class Solution {
  public:
    // Post-order: serialize every subtree into a unique string (structure + values), and use a
    // hashmap to spot when the same serialization appears more than once — that means two
    // structurally-identical subtrees with identical values exist somewhere in the tree.
    bool dupSub(Node* root) {
        unordered_map<string, int> mp;
        bool ans = false;
        solve(root, mp, ans);
        return ans;
    }

    string solve(Node* root, unordered_map<string, int> &mp, bool &ans) {
        if(!root)
            return "#"; // null marker — this is what lets leftAns/rightAns unambiguously encode
                         // "no child here" vs. recursing into an actual subtree's serialization

        string leftAns = solve(root->left, mp, ans);
        string rightAns = solve(root->right, mp, ans);

        string curr = leftAns + "," + rightAns + "," + to_string(root->data); //unique serialization of the subtree rooted at `root`

        //we only want to mark duplicates for size >= 2 (a single repeated leaf value, e.g. two
        //separate leaf nodes both holding 5, isn't considered a "duplicate subtree")
        if(root->left || root->right) {
            mp[curr]++;
            if(mp[curr] == 2) // only mark as duplicate the second time we see
                ans = true;
        }

        return curr; // return the serialization of the current subtree to the parent
    }
};