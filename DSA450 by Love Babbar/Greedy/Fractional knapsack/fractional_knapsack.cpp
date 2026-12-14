#include <bits/stdc++.h>
using namespace std;

class Solution {
  public:
    static bool cmp(vector<double> &a, vector<double> &b) {
        return a[0] > b[0]; //sort in descending order of per unit value
    }

    double fractionalKnapsack(vector<int>& val, vector<int>& wt, int capacity) {
        //store per unit value value and weight in a vector of vectors
        vector<vector<double>> perUnitValue; //<per unit value, weight, value>
        for(int i = 0; i < val.size(); i++) {
            double unitValue = (double)val[i] / wt[i];
            perUnitValue.push_back({unitValue, (double)wt[i], (double)val[i]});
        }

        //sort based on per unit value in descending order
        sort(perUnitValue.begin(), perUnitValue.end(), cmp);

        double totalValue = 0.0;
        for(int i = 0; i < perUnitValue.size(); i++) {
            if(capacity >= perUnitValue[i][1]) { //if the whole item can be taken
                totalValue += perUnitValue[i][2]; //add the value of the item
                capacity -= (int)perUnitValue[i][1]; //reduce the capacity
            } else { //if only a fraction of the item can be taken
                totalValue += perUnitValue[i][0] * capacity; //add the value of the fraction
                break; //knapsack is full
            }
        }

        return totalValue;
    }
};
