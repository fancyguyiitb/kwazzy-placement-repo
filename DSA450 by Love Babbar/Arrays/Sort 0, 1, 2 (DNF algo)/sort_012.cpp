class Solution {
  public:
    // Dutch National Flag algorithm: maintains 3 regions as invariants while scanning once —
    //   [0, low)       all 0s (finalized)
    //   [low, mid)     all 1s (finalized)
    //   [mid, high]    unexplored
    //   (high, n-1]    all 2s (finalized)
    void sort012(vector<int>& arr) {
        int n = arr.size();
        int low = 0, mid = 0, high = n-1;

        while(mid <= high) {
            if(arr[mid] == 0) {
                // arr[low] is either already 0 or (if low==mid) is arr[mid] itself, and everything
                // in [low, mid) is already known to be 1, so this swap is always safe: it moves the
                // 0 into the finalized-0s region and pulls a 1 (or itself) up to be re-examined
                swap(arr[low], arr[mid]); //swap the elements at low and mid indices
                low++;
                mid++; //increment both low and mid pointers
            }

            else if(arr[mid] == 1) {
                // already in the correct region, just extend the finalized-1s zone
                mid++; //increment mid pointer only
            }

            else if(arr[mid] == 2) {
                // swap the 2 out to the finalized-2s region; mid does NOT advance here, because the
                // element swapped in from arr[high] hasn't been examined yet and could be 0, 1, or 2
                swap(arr[mid], arr[high]); //swap the elements at mid and high indices
                high--; //decrement high pointer only
            }
        }
    }
};