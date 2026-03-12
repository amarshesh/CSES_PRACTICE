class Solution {
public:
    const int MOD = 1e9 + 7;
    long long dfs(string &s, int k, int index, vector<long long> &dp) {
        if(index == s.size()) return 1;
        if(dp[index] != -1) return dp[index];
        if(s[index] == '0') return dp[index] = 0;
        long long ans = 0;
        long long num = 0;
        for(int i = index; i < s.size(); i++) {
            num = num * 10 + (s[i] - '0');
            if(num > k) break;
            ans = (ans + dfs(s, k, i + 1, dp)) % MOD;
        }
        return dp[index] = ans;
    }

    int numberOfArrays(string s, int k) {
        vector<long long> dp(s.size(), -1);
        return dfs(s, k, 0, dp);
    }
};