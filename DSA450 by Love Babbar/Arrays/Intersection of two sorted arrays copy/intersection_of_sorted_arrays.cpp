#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    vector<int> intersectionOfTwoSortedArrays(vector<int> &arr1, vector<int> &arr2) {
        vector<int> result;
        int i = 0, j= 0, n = arr1.size(), m = arr2.size();

        while(i < n && j < m) {
            if(arr1[i] == arr2[j]) {
                // both i and j must advance regardless of whether this value was a duplicate we
                // chose not to push — otherwise, whenever arr1[i]==arr2[j] equals result.back(),
                // neither pointer moves and the loop condition never changes: infinite loop.
                if(result.empty() || result.back() != arr1[i]) {
                    result.push_back(arr1[i]);
                }
                i++;
                j++;
            }
            else if(arr1[i] < arr2[j]) {
                i++;
            }
            else {
                j++;
            }
        }
        //no need to add remaining elements from arr1 or arr2, as we are only interested in the intersection

        return result;
    }
};