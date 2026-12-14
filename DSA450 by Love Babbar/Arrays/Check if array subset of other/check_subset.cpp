#include <bits/stdc++.h>
using namespace std;

class Solution {
  public:
    bool isSubset(vector<int> &a, vector<int> &b) {
        // code here
        // "subset" here means MULTISET subset: every occurrence of a value in `a` needs a matching,
        // not-yet-used occurrence in `b`. A plain set only tracks presence/absence, so e.g.
        // a=[1,1,2], b=[1,2,3] would wrongly count as a subset (b only has one 1, but a needs two)
        // — a frequency map is needed to track and consume how many of each value remain in b.
        unordered_map<int, int> freq;
        for(int x : b) {
            freq[x]++; //count occurrences of each value in b
        }

        for(int x : a) {
            if(freq[x] <= 0) {
                return false; //no remaining unmatched occurrence of x in b
            }
            freq[x]--; //consume one occurrence so it can't be reused for a later duplicate in a
        }
        return true;
    }
};