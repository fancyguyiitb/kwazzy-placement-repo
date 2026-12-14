#include <bits/stdc++.h>
using namespace std;

class Solution {
  public:
    // Assumes s contains only uppercase letters and spaces (matching the keypad map's keys below);
    // a lowercase letter or any other unmapped character would silently look up a default-inserted
    // empty string (unordered_map::operator[] never fails, it just inserts "" for a missing key),
    // producing no digits for that character rather than an error.
    string printSequence(string &s) {
        // create a hashmap to store the mapping of characters to their corresponding mobile keypad numbers
        unordered_map<char, string> keypad = {
          {'A', "2"}, {'B', "22"}, {'C', "222"},
          {'D', "3"}, {'E', "33"}, {'F', "333"},
          {'G', "4"}, {'H', "44"}, {'I', "444"},
          {'J', "5"}, {'K', "55"}, {'L', "555"},
          {'M', "6"}, {'N', "66"}, {'O', "666"},
          {'P', "7"}, {'Q', "77"}, {'R', "777"}, {'S', "7777"},
          {'T', "8"}, {'U', "88"}, {'V', "888"},
          {'W', "9"}, {'X', "99"}, {'Y', "999"}, {'Z', "9999"},
          {' ', "0"}
        };
        string ans = "";
        for(char ch : s)
          ans += keypad[ch];
        return ans;
    }
};