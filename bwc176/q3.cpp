#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    long long dfs(int i,
                  bool prevTaken,
                  vector<int>& nums,
                  vector<int>& colors,
                  vector<vector<long long>>& dp) {
        
        if (i >= nums.size())
            return 0;

        if (dp[i][prevTaken] != -1)
            return dp[i][prevTaken];
        long long skip = dfs(i + 1, false, nums, colors, dp);
        long long take = 0;
        if (!prevTaken || colors[i] != colors[i - 1]) {
            take = nums[i] + dfs(i + 1, true, nums, colors, dp);
        }
        return dp[i][prevTaken] = max(skip, take);
    }
    long long rob(vector<int>& nums, vector<int>& colors) {
        int n = nums.size();
        vector<vector<long long>> dp(n, vector<long long>(2, -1));
        return dfs(0, false, nums, colors, dp);
    }
};
