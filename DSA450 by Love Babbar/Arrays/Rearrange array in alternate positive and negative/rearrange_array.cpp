#include <bits/stdc++.h>
using namespace std;

class Solution {
  public:
    void rearrange(vector<int> &arr) {
        //even indices will have positive numbers and odd indices will have negative numbers
        int n = arr.size();
        vector<int> pos, neg;
        for(int i=0; i<n; i++) {
            if(arr[i] >= 0) {
                pos.push_back(arr[i]);
            }
            else {
                neg.push_back(arr[i]);
            }
        }

        int i=0, j=0, k=0;
        while(i < pos.size() && j < neg.size()) {
            if(k % 2 == 0) {
                arr[k] = pos[i];
                i++;
            }
            else {
                arr[k] = neg[j];
                j++;
            }
            k++;
        }

        // If pos.size() != neg.size(), the loop above stops as soon as the SHORTER of the two runs
        // out, leaving arr[k..n-1] holding stale original values instead of the leftover elements.
        // Append whichever list still has elements remaining, in order, to fill out the rest of arr.
        while(i < pos.size()) {
            arr[k] = pos[i];
            i++;
            k++;
        }
        while(j < neg.size()) {
            arr[k] = neg[j];
            j++;
            k++;
        }
    }
};