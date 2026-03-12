#include<bits/stdc++.h> 
using namespace std;
class Solution {
public:
    int dfs( int index, vector<int> & costs, vector<int> & days, vector<int> & dp){
        if( index >= days.size()) return 0;
        if( dp[index] != -1) return dp[index];
        if( days[index] == 0){
            return dfs( index + 1, costs, days, dp);
        }
        int day1 = costs[0] + dfs( index + 1, costs, days, dp);
        int day2 = costs[1] + dfs( index + 7, costs, days, dp);
        int day3 = costs[2] + dfs( index + 30, costs, days, dp);
        return dp[index] =  min( day1, min( day2, day3));
    }
    int mincostTickets(vector<int>& days, vector<int>& costs) {
        vector<int> temp ( days.back() + 1, 0);
        for( auto it : days){
            temp[it] = it;
        }
        vector<int> dp ( temp.size() + 1, -1);
        temp.erase(temp.begin());
        return dfs( 0, costs, temp, dp);
    }
};
