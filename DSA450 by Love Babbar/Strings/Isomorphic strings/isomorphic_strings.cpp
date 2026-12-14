#include <bits/stdc++.h>
using namespace std;

class Solution {
  public:
    // Isomorphic means a BIJECTIVE (one-to-one AND onto) character mapping — checking only
    // s1->s2 would allow two different s1 characters to both map to the same s2 character (a
    // many-to-one mapping, which isn't a valid bijection). Tracking the reverse mapping s2->s1
    // too is what catches that case and enforces a true one-to-one correspondence in both directions.
    bool areIsomorphic(string &s1, string &s2) {
        if (s1.length() != s2.length()) {
            return false;
        }

        int n = s1.length();
        unordered_map<char, char> mp1, mp2; //two maps to check for mapping in both directions

        for(int i = 0; i < n; i++) {
            char ch1 = s1[i];
            char ch2 = s2[i];

            //check s1 -> s2 mapping
            if (mp1.find(ch1) != mp1.end()) {
                if (mp1[ch1] != ch2) {
                    return false;
                }
            } else {
                mp1[ch1] = ch2;
            }

            //check s2 -> s1 mapping
            if(mp2.find(ch2) != mp2.end()) {
                if(mp2[ch2] != ch1)
                    return false;
            }
            else {
                mp2[ch2] = ch1;
            }
        }
        return true;
    }
};