#include<bits/stdc++.h>
using namespace std;
class Solution {
public:
    int dfs( vector<int> & cost, int index, vector<int> & dp){
        if( index >= cost. size()){
                return 0;
        }
        if( dp[index] != -1) return dp[index];
        int take = cost[index] + dfs(cost, index + 1, dp);
        int take2 = cost[index] + dfs(cost, index + 2, dp);
        return dp[index] = min( take, take2);
    }
    int minCostClimbingStairs(vector<int>& cost) {
     
        int totalcost1 = INT_MAX;
        int totalcost2 = INT_MAX;
        vector<int>dp( cost.size() + 1, -1);
        totalcost1 = dfs( cost, 0, dp);
        totalcost2 = dfs( cost, 1, dp);
        return min( totalcost1, totalcost2);
    }
};