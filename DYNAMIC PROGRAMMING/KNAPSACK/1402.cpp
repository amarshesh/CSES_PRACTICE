#include<bits/stdc++.h>
using namespace std;
class Solution {
public:
   int dfs(vector<int>& stats,
        int index,
        int time,
        vector<vector<int>>& dp) {
    if(index == stats.size()) return 0;
    if(dp[index][time] != INT_MIN)
        return dp[index][time];
    int take = stats[index] * time +
               dfs(stats, index+1, time+1, dp);
    int skip = dfs(stats, index+1, time, dp);

    return dp[index][time] = max(take, skip);
}

int maxSatisfaction(vector<int>& satisfaction) {
    sort(satisfaction.begin(), satisfaction.end());
    int n = satisfaction.size();

    vector<vector<int>> dp(n, vector<int>(n+2, INT_MIN));

    return dfs(satisfaction, 0, 1, dp);
}
};
