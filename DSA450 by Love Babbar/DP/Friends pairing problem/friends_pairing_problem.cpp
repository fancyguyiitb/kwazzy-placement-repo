class Solution {
  public:
    int countFriendsPairings(int n) {
        // code here
        vector<int> dp(n + 1, -1);
        return solveMem(n, dp);
    }

    int solveMem(int n, vector<int> &dp) {
        //base case: if we have 1 or 2 friends, return n
        if(n <= 2)
            return n;

        //if we have already solved the problem for n friends, return the answer
        if(dp[n] != -1)
            return dp[n];

        //if we have n friends, we can either pair the nth friend with any of the (n-1) friends or leave him single

        //leave single: means we have to solve the problem for (n-1) friends
        int single = solveMem(n - 1, dp);
        int paired = (n - 1) * solveMem(n - 2, dp); //choose one of the remaining n - 1 friedns and pair them with the n-2 remaining friends
        return dp[n] = single + paired;
    }

    int solveRec(int n) {
        //base case: if we have 1 or 2 friends, return n
        if(n <= 2)
            return n;

        //if we have n friends, we can either pair the nth friend with any of the (n-1) friends or leave him single

        //leave single: means we have to solve the problem for (n-1) friends
        int single = solveRec(n - 1);
        int paired = (n - 1) * solveRec(n - 2); //choose one of the remaining n - 1 friedns and pair them with the n-2 remaining friends
        return single + paired;
    }
};
