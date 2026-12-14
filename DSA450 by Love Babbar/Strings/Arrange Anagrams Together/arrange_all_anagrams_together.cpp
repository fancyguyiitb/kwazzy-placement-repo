#include <bits/stdc++.h>
using namespace std;

class Solution {
  public:
    // Groups should appear in the order their first member first occurred in `arr`. NOTE: std::map
    // does NOT preserve insertion order — it iterates in KEY order (lexicographic on the sorted
    // anagram-key), which is a different thing. e.g. for arr=["god","dog","act","cat","tac"], "god"
    // occurs first, but its key "dgo" sorts AFTER "act"'s key "act" alphabetically, so a plain
    // std::map would wrongly emit the "act" group before the "god"/"dog" group. Fixed here by using
    // an unordered_map for O(1) grouping, plus a separate `order` list recording each key's first
    // occurrence to control the final iteration order.
    vector<vector<string>> anagrams(vector<string>& arr) {
        unordered_map<string, vector<string>> mp; //sorted string -> all original strings that are anagrams of it
        vector<string> order; //records each distinct key in the order it was FIRST seen

        for(string str : arr) {
            string key = str;
            sort(key.begin(), key.end()); //sort the string to get the key

            if(mp.find(key) == mp.end())
                order.push_back(key); //first time seeing this key: remember its position

            mp[key].push_back(str); //push the original string in the vector of that key
        }

        vector<vector<string>> ans;

        for(const string &key : order) {
            ans.push_back(mp[key]); //push the vector of anagrams, in first-occurrence order
        }

        return ans;
    }
};