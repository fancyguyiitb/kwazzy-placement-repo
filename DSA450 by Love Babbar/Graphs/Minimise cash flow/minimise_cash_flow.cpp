#include <bits/stdc++.h>
using namespace std;

class Solution {
  public:
    vector<vector<int>> minCashFlow(vector<vector<int>> &transaction) {
        //find net cash flow for every person
        int n = transaction.size();
        vector<int> netCashFlow(n, 0);
        for(int i = 0; i < n; i++) {
            for(int j = 0; j < n; j++) {
                netCashFlow[i] += (transaction[j][i] - transaction[i][j]); //money owed to i - money owed by i
            }
        }

        //split people into creditors and debtors
        vector<pair<int, int>> creditors, debtors;
        for(int i = 0; i < n; i++) {
            if(netCashFlow[i] > 0) {
                creditors.push_back({i, netCashFlow[i]});
            } else if(netCashFlow[i] < 0) {
                debtors.push_back({i, netCashFlow[i]});
            }
        }

        //settle debts: match highest creditor with highest debtor, and repeat until all debts are settled
        vector<vector<int>> result;
        int i = 0, j = 0;
        while(i < creditors.size() && j < debtors.size()) {


    }
};
