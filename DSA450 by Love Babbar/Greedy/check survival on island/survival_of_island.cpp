#include <bits/stdc++.h>
using namespace std;

class Solution {
  public:
    // Can she survive S days, needing M food/day, when she can buy at most N food on any
    // non-Sunday day (food can be stockpiled in advance, so only the TOTAL amount buyable across
    // all available days matters, not the day-by-day order)? Day 1 is assumed to be a Monday, so
    // Sundays fall on day 7, 14, 21, ... -> S/7 of them within S days.
    int minimumDays(int S, int N, int M) {

        int sundays = S / 7;
        int buyingDays = S - sundays; // Total days we can buy food in S days
        int totalFood = S * M; // Total food we need in S days

        // BUG FIX: `ans` was used without ever being declared — a compile error ("'ans' was not
        // declared in this scope"). Declaring it here.
        int ans;
        if(totalFood % N == 0)
            ans =  totalFood / N; // If total food required is divisible by food we can buy every day, we can survive in (S * M) / N days

        else
            ans = totalFood / N + 1; // If total food required is not divisible by food we can buy every day, we can survive in (S * M) / N + 1 days

        // `ans` is the minimum number of BUYING days needed to accumulate enough total food;
        // if that fits within the number of buying days actually available in S days, survival
        // is possible using exactly that many shopping trips (she just needs to buy FULLY on
        // `ans` of the available days — order/timing doesn't matter since food is stockpiled).
        if(ans <= buyingDays) // If we can survive in buying days, return ans
            return ans;

        else // If we can't survive in buying days, return -1
            return -1;
    }
};