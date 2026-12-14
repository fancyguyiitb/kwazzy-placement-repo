#include <bits/stdc++.h>
using namespace std;

class Solution {
    public:
        // Lomuto-style partition: `index` marks the boundary of the finalized "all negatives so far"
        // region [0, index). Every negative found at i is swapped into that boundary and the boundary
        // grows; positives are simply skipped over (left where the scan finds them, or eventually
        // swapped further right by a later negative). This preserves the RELATIVE ORDER of the
        // negatives (each one lands at the next available front slot, in the order encountered), but
        // does NOT preserve the relative order of the positives.
        void moveNegativesToStart(vector<int> &arr) {
            int index = 0; // Initialize index for the next negative number
            for(int i=0; i < arr.size(); i++) {
                if(arr[i] < 0) {
                    swap(arr[i], arr[index]); // Swap the current negative number with the number at the index
                    index++; // Move the index to the next position for the next negative number
                }
            }
        }
};