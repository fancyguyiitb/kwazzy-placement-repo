#include <bits/stdc++.h>
using namespace std;

// Check whether s2 is a rotation of s1 (e.g. "abcd" -> "cdab").
// Idea: every rotation of s1 is a substring of s1 + s1, and a string of the same
// length that appears in s1 + s1 must be a rotation.
// Time: O(n) average with find (O(n) guaranteed with KMP), Space: O(n) for s1 + s1
class Solution {
  public:
    bool areRotations(string &s1, string &s2) {
        //rotations have the same length; without this, any substring of s1+s1 (like "bc" for "abcd") would pass
        if(s1.size() != s2.size())
            return false;

        //key: all rotations of s1 reside within s1 + s1
        //build it in a local string, since s1 is passed by reference and s1 += s1 would modify the caller's string
        string doubled = s1 + s1;

        return doubled.find(s2) != string::npos;
    }
};
