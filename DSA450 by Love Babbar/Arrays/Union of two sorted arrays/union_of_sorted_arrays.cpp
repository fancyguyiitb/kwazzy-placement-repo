#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    vector<int> unionOfTwoSortedArrays(vector<int> &arr1, vector<int> &arr2) {
        vector<int> result;
        int i = 0, j= 0, n = arr1.size(), m = arr2.size();

        while(i < n && j < m) {
            if(arr1[i] <= arr2[j]) {
                // i must advance regardless of whether arr1[i] was a duplicate we chose not to push
                // — otherwise, whenever arr1[i] equals result.back(), i (and the loop condition)
                // never changes and this becomes an infinite loop.
                if(result.empty() || result.back() != arr1[i]) {
                    result.push_back(arr1[i]);
                }
                i++;
            }
            else {
                // same reasoning as above, mirrored for j
                if(result.empty() || result.back() != arr2[j]) {
                    result.push_back(arr2[j]);
                }
                j++;
            }
        }

        //add remaining elements from arr1
        while(i < n) {
            if(result.empty() || result.back() != arr1[i]) {
                result.push_back(arr1[i]);
            }
            i++;
        }
        //add remaining elements from arr2
        while(j < m) {
            if(result.empty() || result.back() != arr2[j]) {
                result.push_back(arr2[j]);
            }
            j++;
        }

        return result;
    }
};