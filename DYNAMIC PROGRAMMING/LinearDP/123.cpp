#include<bits/stdc++.h>
using namespace std;
class Solution {
public:
    int dfs( vector<int> & prices, int index, bool hasstock, int n, int k , vector<vector<vector<int>>> & dp){
        if( k == 0 or index == n ) return 0;
        if( dp[index][hasstock][k] != -1 ) return dp[index][hasstock][k];
        if( hasstock){
            int take = dfs( prices, index + 1, false, n, k - 1, dp) + prices[index];
            int nottake = dfs( prices, index + 1, true, n, k, dp);
            return dp[index][hasstock][k] = max(take, nottake);
        }else {
            int take = dfs( prices, index + 1, true, n, k, dp) - prices[index];
            int nottake = dfs( prices, index + 1, false, n, k, dp   );
            return dp[index][hasstock][k] = max(take, nottake);
        }
    }
    int maxProfit(vector<int>& prices) {
        vector<vector<vector<int>>> dp( prices.size(), vector<vector<int>>( 2, vector<int>( 3, -1)));
        int n = prices.size();
        return dfs( prices, 0, false, n, 2, dp);
    }
};