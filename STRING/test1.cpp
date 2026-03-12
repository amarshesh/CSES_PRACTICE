#include <bits/stdc++.h>
using namespace std;
const int MOD = 1000000007;

int countWays(string &s, vector<string> &vs, int pos, vector<long long> &dp) {
    if (pos == s.size()) return 1; // ek valid way mila
    if (dp[pos] != -1) return dp[pos];

    long long total = 0;
    for (string &curr : vs) {
        int len = curr.size();
        if (pos + len <= s.size() && s.substr(pos, len) == curr) {
            total = (total + countWays(s, vs, pos + len, dp)) % MOD;
        }
    }
    return dp[pos] = total;
}

int main() {
    string s;
    cin >> s;
    int n;
    cin >> n;
    vector<string> vs(n);
    for (int i = 0; i < n; i++) {
        cin >> vs[i];
    }
    vector<long long> dp(s.size(), -1);
    cout << countWays(s, vs, 0, dp) % MOD << endl;
}
