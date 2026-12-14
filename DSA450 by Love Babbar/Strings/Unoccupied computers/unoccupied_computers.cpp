#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    int solve(int n, string s) {

        // 0 = not seen
        // 1 = has computer
        // 2 = rejected
        vector<int> state(26, 0);

        int availableComputers = n;
        int rejected = 0;

        for(char c : s) {

            int index = c - 'A';

            // First occurrence = arrival
            if(state[index] == 0) {

                if(availableComputers > 0) { //if there is a computer available, assign it to the customer
                    state[index] = 1;
                    availableComputers--;
                }
                else {
                    state[index] = 2; //mark the customer as rejected since there are no available computers
                    rejected++;
                }
            }

            // Second occurrence = departure
            else if(state[index] == 1) {

                // Only someone who actually got a computer
                // can free one.
                availableComputers++;
                state[index] = 0;
            }

            // state == 2 means rejected customer is leaving.
            // They never occupied a computer, so do nothing.
            else {
                state[index] = 0;
            }
        }

        return rejected;
    }
};