#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int mod = 1e9+7;
    int dp[501][51][2][2];
    int lps[51];

    void buildLPS(string &evil){
        for(int i=1;i<evil.size();i++){
            int j = lps[i-1];
            while(j>0 && evil[i]!=evil[j]) j = lps[j-1];
            if(evil[i]==evil[j]) j++;
            lps[i] = j;
        }
    }

    int dfs(string &s1,string &s2,string &evil,int i,int matched,bool low,bool high){
        if(matched == evil.size()) return 0;
        if(i == s1.size()) return 1;
        int &res = dp[i][matched][low][high];
        if(res != -1) return res;
        char from = low ? s1[i] : 'a';
        char to   = high ? s2[i] : 'z';
        long ans = 0;

        for(char c = from; c <= to; c++){

            int j = matched;

            while(j > 0 && evil[j] != c)
                j = lps[j-1];

            if(evil[j] == c)
                j++;

            ans += dfs(
                s1,s2,evil,
                i+1,
                j,
                low && (c==from),
                high && (c==to)
            );

            ans %= mod;
        }

        return res = ans;
    }

    int findGoodStrings(int n,string s1,string s2,string evil){
        memset(dp,-1,sizeof(dp));
        memset(lps,0,sizeof(lps));
        buildLPS(evil);
        return dfs(s1,s2,evil,0,0,1,1);
    }
};