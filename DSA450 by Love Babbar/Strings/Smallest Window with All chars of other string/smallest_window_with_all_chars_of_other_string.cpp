#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    // `required` = TOTAL count of characters needed (sum over all types, e.g. p="aa" -> required=2),
    // and `formed` is a per-type-capped running count: each occurrence only increments `formed` if
    // it's still needed (have[idx] <= need[idx]), so a character's contribution to `formed` can
    // never exceed its own requirement. formed reaches `required` exactly when every character
    // type's need is fully met — a valid alternative to the more common "count of satisfied
    // DISTINCT character types" formulation of this sliding window.
    string minWindow(string &s, string &p) {

        if(p.size() > s.size())
            return "";

        // Sized 256 and indexed by the raw (unsigned) character value, not `c - 'a'` — a 26-slot,
        // 'a'-relative table only works for lowercase input. Indexing with `c - 'a'` on an
        // uppercase letter (or any character before 'a') produces a negative index, which as an
        // unsigned vector index becomes a huge out-of-bounds value — confirmed via testing: the
        // classic example s="ADOBECODEBANC", p="ABC" crashes with an out-of-bounds assertion on
        // the 26-slot version, since 'A' - 'a' = -32.
        vector<int> need(256, 0);
        vector<int> have(256, 0);

        // Frequency required from p
        for(unsigned char c : p)
            need[c]++;

        int required = p.size();
        int formed = 0;

        int left = 0;

        int bestStart = -1;
        int bestLen = INT_MAX;

        for(int right = 0; right < s.size(); right++) {

            unsigned char idx = s[right];
            have[idx]++;

            // This occurrence actually satisfies a required character
            if(have[idx] <= need[idx])
                formed++;

            // Window contains everything required
            while(formed == required) {

                // Update answer
                int windowLen = right - left + 1;

                if(windowLen < bestLen) {
                    bestLen = windowLen;
                    bestStart = left;
                }

                // Remove left character
                unsigned char leftIdx = s[left];

                if(have[leftIdx] <= need[leftIdx])
                    formed--;

                have[leftIdx]--;
                left++;
            }
        }

        if(bestStart == -1)
            return "";

        return s.substr(bestStart, bestLen);
    }
};