#include <bits/stdc++.h>
using namespace std;

class Solution {
  public:
    int minimumNumberOfSwaps(string& s) {
        int openBrackets = 0, closeBrackets = 0, swaps = 0, imbalance = 0;

        for(char ch : s) {
            if(ch == '[') {
                openBrackets++;
                if(imbalance > 0) {
                    swaps += imbalance;
                    imbalance--;
                }
            } else if(ch == ']') {
                closeBrackets++;
                imbalance = closeBrackets - openBrackets;
            }
        }

        return swaps;
    }
};