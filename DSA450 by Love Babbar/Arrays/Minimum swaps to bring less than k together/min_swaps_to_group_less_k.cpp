#include <bits/stdc++.h>
using namespace std;

class Solution {
  public:
    int minSwap(vector<int>& arr, int k) {
        //count the number of elements which are less than or equal to k
        // this also fixes the required WINDOW SIZE: if there are `count` such elements total, the
        // final grouped-together block must span exactly `count` positions somewhere in the array
        int count = 0;
        for(int i=0; i<arr.size(); i++){
            if(arr[i] <= k){
                count++;
            }
        }

        //slide a window of size count and find the number of elements which are greater than k in that window, those are the elements which need to be swapped
        // (each element >k currently inside the window can be swapped with a "<=k" element
        // currently outside it, one swap per pair, so #swaps needed = #(>k elements) in the window)
        int currWindow = 0;

        for(int i=0; i <= count - 1; i++){
            if(arr[i] <= k){
                currWindow++;
            }
        }

        int ans = count - currWindow; // count - currWindow = number of elements >k in this window

        // slide the window one position at a time across the rest of the array, maintaining
        // currWindow incrementally instead of rescanning the whole window each time
        for(int i = count; i < arr.size(); i++) {
            if(arr[i] <= k)
                currWindow++; // new element entering the window from the right

            if(arr[i - count] <= k)
                currWindow--; // old element leaving the window from the left

            ans = min(ans, count - currWindow);
        }

        return ans;
    }
};
