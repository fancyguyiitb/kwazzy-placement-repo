#include <bits/stdc++.h>
using namespace std;

// Common elements present in every row of an n x m matrix (rows need not be sorted).
// Idea: mp[x] = number of consecutive rows (starting from row 0) that contain x.
// While scanning row i, x is only promoted from i to i+1, so:
//  - x missing from any earlier row can never catch up
//  - duplicates within the same row are counted once (after the first hit, mp[x] is i+1, not i)
// Time: O(n * m) + O(k log k) for sorting k answers, Space: O(m)
class Solution {
    public:
        vector<int> commonElements(vector<vector<int>> &mat, int n, int m) {
            unordered_map<int, int> mp;
            vector<int> ans;
            
            for(int i = 0; i < n; i++) {
                for(int j = 0; j < m; j++) {
                    if(i == 0) { //first row, so we can add all elements to the map, but avoid duplicates, we will only add the first occurrence of each element
                        if(mp.find(mat[i][j]) == mp.end()) {
                            mp[mat[i][j]]++;
                        }
                    } else {
                        //note: mp[] inserts a 0 entry for unseen values, harmless since 0 != n
                        if(mp[mat[i][j]] == i) { //only add the element if it was present in all previous rows (also skips repeats within this row)
                            mp[mat[i][j]]++;
                        }
                    }
                }
            }
            
            for(auto it : mp) {
                if(it.second == n) {
                    ans.push_back(it.first); //only add the element if it was present in all rows, its frequency will be equal to the number of rows
                }
            }
            
            sort(ans.begin(), ans.end()); //sort the answer vector to return the common elements in sorted order
            return ans;
        }
};