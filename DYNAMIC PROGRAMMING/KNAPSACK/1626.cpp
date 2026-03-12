#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int maxi = INT_MIN;
    void dfs( vector<pair<int, int > >& v, int idx, int currentScore, int lastScore, vector<int> & dp){
        if( idx >= v.size()) {
            maxi = max(maxi, currentScore);
            return;
        }
        if( dp[idx] != -1 and dp[idx] >= currentScore) return;
        dp[idx] = max(dp[idx], currentScore);
        if( v[idx].second >= lastScore){
            // agar currnet socre > last core matlab bada player ka power jyada hai to ....bas
            dfs(v, idx + 1, currentScore + v[idx].second, v[idx].second, dp);
        }
        dfs(v, idx + 1, currentScore, lastScore, dp );
    }
    int bestTeamScore(vector<int>& scores, vector<int>& ages) {
         vector<pair<int, int > > v;
         for( int i = 0; i < scores.size(); i++){
            v.push_back({ages[i], scores[i]});
         }
         sort(v.begin(), v.end());
         vector<int> dp(v.size(), -1);
         dfs( v, 0, 0, 0, dp);
         return maxi;
    }
};
