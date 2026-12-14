class Solution {
  public:
    // Sort + two pointers, same skeleton as 3Sum but counting triplets under a threshold instead of
    // finding an exact match. The key trick: once arr[i]+arr[j]+arr[k] < sum for the CURRENT j and
    // k, every k' with j < k' <= k also satisfies arr[i]+arr[j]+arr[k'] < sum (since the array is
    // sorted ascending, arr[k'] <= arr[k]) — so all (k-j) triplets from that fixed j, paired with
    // every index between j+1 and k, count at once without needing to check each individually.
    int countTriplets(int sum, vector<int>& arr) {
        int n = arr.size();
        int cnt = 0;

        sort(arr.begin(), arr.end());

        for(int i=0; i<n-2; i++) {

            int j = i + 1, k = n-1;

            while(j < k) {
                int temp = arr[i] + arr[j] + arr[k];

                if(temp < sum) {
                    cnt += k - j; // every k' in (j, k] pairs with this j to also give a sum < target
                    ++j;
                }
                else
                    --k; // sum too big; shrink from the right to reduce it
            }
        }

        return cnt;
    }
};