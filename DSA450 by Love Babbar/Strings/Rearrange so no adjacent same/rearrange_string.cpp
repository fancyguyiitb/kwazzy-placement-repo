#include <bits/stdc++.h>
using namespace std;

class Solution {
  public:
    // Greedy: repeatedly place the two currently-most-frequent characters next to each other,
    // decrement their counts, and push them back if any occurrences remain. Since each iteration
    // pops exactly 2 distinct character types and pushes back only those still remaining, the loop
    // condition `pq.size() > 1` guarantees at most ONE distinct character type is ever left over
    // once it exits — so checking just pq.top() afterward (not the whole queue) is sufficient.
    bool canRearrange(string& s) {
        unordered_map<char, int> freq;
        for(char ch : s)
            freq[ch]++;

        // priority_queue<pair<int,char>> is a max-heap ordered by frequency first (pair's default
        // comparison), so pq.top() always gives the currently most frequent remaining character
        priority_queue<pair<int, char>> pq;
        for(auto it : freq)
            pq.push({it.second, it.first});

        vector<char> ans; // builds a valid arrangement as a side effect, though only feasibility (the bool) is returned
        while(pq.size() > 1) {
            char ch1 = pq.top().second;
            int freq1 = pq.top().first;
            pq.pop();
            char ch2 = pq.top().second;
            int freq2 = pq.top().first;
            pq.pop();

            ans.push_back(ch1); freq1--;
            ans.push_back(ch2); freq2--;

            if(freq1 > 0)
                pq.push({freq1, ch1});

            if(freq2 > 0)
                pq.push({freq2, ch2});
        }

        //if an element still reamins in pq, its freq must be 1: if it were >1, that many leftover
        //occurrences of the SAME character would have to sit adjacent to each other at the end,
        //since there's no other character type left to interleave with
        if(!pq.empty())
            if(pq.top().first != 1)
                return false;

        return true;
    }
};