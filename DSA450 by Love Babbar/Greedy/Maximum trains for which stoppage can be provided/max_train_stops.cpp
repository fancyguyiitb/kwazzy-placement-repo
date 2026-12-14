#include <bits/stdc++.h>
using namespace std;

class Solution {
  public:
    // Sort by station first so that all trains for the same platform end up grouped together
    // and contiguous, then by end time within each group — this lets a single linear pass apply
    // the classic activity-selection greedy (earliest finish first) independently per station.
    static bool cmp(vector<int> &a, vector<int> &b) {
        if(a[2] != b[2])
            return a[2] < b[2]; //station/paltform number first

        return a[1] < b[1]; //sort in ascending order of end time
    }
    // Each station/platform is an INDEPENDENT instance of the activity selection problem (see
    // "Activity selection problem"): maximize trains stopped at that one platform, then sum
    // across all platforms. `lastEndTime[station]` tracks, per station, the finish time of the
    // last train actually scheduled there.
    int maxStop(int m, vector<vector<int>> &trains) {
        //sort the trains based on their end time
        sort(trains.begin(), trains.end(), cmp);

        int count = 0;
        vector<int> lastEndTime(m + 1, -1); //to keep track of the last end time for each station/platform

        for(auto train : trains) {
            int start = train[0];
            int end = train[1];
            int station = train[2];

            //if the train can be scheduled at the station/platform
            if(start > lastEndTime[station]) {
                count++; //increment the count of trains for which stoppage can be provided
                lastEndTime[station] = end; //update the last end time for this station/platform
            }
        }

        return count; //return the maximum number of trains for which stoppage can be provided
    }
};