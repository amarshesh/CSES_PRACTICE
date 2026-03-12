#include<bits/stdc++.h>
using namespace std;
class Solution {
public:
   int dfs(vector<int> &v, unordered_map<int, int> &mp, int index, int n, vector<int> &dp){
    if(index >= n) return 0;
    if(dp[index] != -1) return dp[index];
    int take = v[index] * mp[v[index]];
    if(index + 1 < n && v[index] + 1 == v[index + 1]){
        take += dfs(v, mp, index + 2, n, dp);
    } else {
        take += dfs(v, mp, index + 1, n, dp);
    }
    int skip = dfs(v, mp, index + 1, n, dp);
    return dp[index] =   max(take, skip);
}
    int deleteAndEarn(vector<int>& nums) {
        unordered_map<int, int> mp;
        for( auto it : nums){
            mp[it]++;
        }
        vector<int> v = nums;   
        sort(v.begin(), v.end());
        v.erase(std::unique(v.begin(), v.end()), v.end());
        int n = v.size();
        vector<int> dp( n + 1, -1);
        int ans = dfs( v, mp, 0, n, dp);
        return ans;
    }
};