#include<bits/stdc++.h>
using namespace std;
class Solution {
public:
     int MOD = 1000000007;
    vector<vector<vector<int>>> dp;
    int dfs(int pos, int n, int A_used, int L_streak) {
        if (A_used == 2) return 0;
        if (L_streak == 3) return 0;
        if (pos == n) return 1;
        if (dp[pos][A_used][L_streak] != -1)
            return dp[pos][A_used][L_streak];
        long long ans = 0;
        ans += dfs(pos + 1, n, A_used, 0);
        ans += dfs(pos + 1, n, A_used + 1, 0);
        ans += dfs(pos + 1, n, A_used, L_streak + 1);
        return dp[pos][A_used][L_streak] = ans % MOD;
    }
    int checkRecord(int n) {
        dp.assign(n + 1, vector<vector<int>>(2, vector<int>(3, -1)));
        return dfs(0, n, 0, 0);
    }
};