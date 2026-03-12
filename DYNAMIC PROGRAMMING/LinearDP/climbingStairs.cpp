#include<bits/stdc++.h>
using namespace std;
class Solution {
public:
    int dfs(int end, int start, vector<int> & dp){
        if( start > end) return 0;
        if( start == end){
            return 1;
        }
        if( dp[start] != 0){
            return dp[start];
        }
        int oneStep = dfs( end, start + 1, dp);
        int twoStep = dfs( end , start + 2, dp);
        return dp[start] = oneStep + twoStep;
    }
    int climbStairs(int n) {
        vector<int> dp( n+1, 0);
        return dfs( n, 0, dp);
    }
};