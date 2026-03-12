#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    int len = INT_MAX;
    int dp[2001][2001];

    bool is_pallindrom(string &s, int l, int r){
        while(l <= r){
            if(s[l] != s[r]) return false;
            l++; r--;
        }
        return true;
    }

    void solve(string &s, int start, int i, int count){
        if(count >= len) return;
        if(i == s.size()){
            if(is_pallindrom(s, start, i-1)){
                len = min(len, count);
            }
            return;
        }

        if(dp[start][i] <= count) return;
        dp[start][i] = count;
        solve(s, start, i+1, count);
        if(is_pallindrom(s, start, i-1)){
            solve(s, i, i+1, count+1);
        }
    }

    int minCut(string s){
        memset(dp, 1e9, sizeof(dp));
        solve(s, 0, 1, 0);
        return len;
    }
};