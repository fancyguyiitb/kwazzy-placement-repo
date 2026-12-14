#include <bits/stdc++.h>
using namespace std;

class Solution {
  public:
    bool wildCard(string &txt, string &pat) {
        return solveRec(txt.size() - 1, pat.size() - 1, txt, pat);
    }

    bool solveRec(int i, int j, string &txt, string &pat) {
        if(i < 0 && j < 0) // both strings are exhausted
            return true;

        if(i >= 0 && j < 0) // pattern is exhausted but text is not
            return false;
        
        if(i < 0 && j >= 0) { // text is exhausted but pattern is not
            for(int k = 0; k <= j; k++) {
                if(pat[k] != '*') // if any character in pattern is not '*', return false
                    return false;
            }

            return true; // all characters in pattern are '*', return true
        }

        //if current characters match
        if(txt[i] == pat[j] || pat[j] == '?') {
            return solveRec(i - 1, j - 1, txt, pat);
        }

        else if(pat[j] == '*') //replace '*' with empty sequence or any character
            return solveRec(i, j - 1, txt, pat) || solveRec(i - 1, j, txt, pat);

        //characters don't match
        return false;
};