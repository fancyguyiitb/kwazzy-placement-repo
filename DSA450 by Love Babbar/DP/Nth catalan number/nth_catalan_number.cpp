class Solution {
  public:
    int findCatalan(int n) {
        // code here
        
    }
};

int solveRec(int n) {
    if(n == 0 || n == 1)
        return 1;

    C[n] = 0;

for(int i = 0; i < n; i++) {
    C[n] += C[i] * C[n-1-i];
}
}