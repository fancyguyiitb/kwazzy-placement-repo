class Solution {
  public:
    // `arr` is the level-order traversal of a binary tree; a BST's INORDER traversal must be
    // sorted, so this reduces to: "minimum adjacent-swap-free swaps to sort this array" (same
    // problem as the classic "Minimum swaps to sort an array", applied here to the level-order
    // values — swapping any two array elements corresponds to swapping those two nodes in the tree).
    int minSwaps(vector<int>& arr) {
        //sort the array: since inorder of bst is sorted, we can find the number of swaps required to sort the array
        vector<pair<int, int>> sorted;
        for(int i=0; i<arr.size(); i++) {
            sorted.push_back({arr[i], i});
        }

        sort(sorted.begin(), sorted.end());

        int count = 0;

        // Cycle-sort approach: at each position i, `sorted[i].second` is the ORIGINAL index that
        // value belongs at (post-sort). If it's not already i, swap it directly into its correct
        // slot (sorted[sorted[i].second]) and recheck the same position i (via --i, since whatever
        // just got swapped INTO position i might also be out of place). Each swap places at least
        // one more element permanently, so the total swap count equals sum over all cycles of
        // (cycle length - 1) — the standard minimum-swaps-to-sort result.
        for(int i=0; i < arr.size(); i++) {
            //check if current is where it shoudl be, else, swap
            if(sorted[i].second != i) {
                swap(sorted[i], sorted[sorted[i].second]);
                count++;
                --i;
            }
        }

        return count;
    }
};