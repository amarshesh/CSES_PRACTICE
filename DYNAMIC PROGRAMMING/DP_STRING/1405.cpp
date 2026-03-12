
#include<bits/stdc++.h>
using namespace std;

class Solution {
public:
    string res = "";
    int len = 0;
    void dfs(int a, int b, int c, string currentString, vector<vector<vector<int>>>& dp){

        if(currentString.size() > len){
            len = currentString.size();
            res = currentString;
        }
        if( dp[a][b][c] != -1) return;
        dp[a][b][c] = 1;
        if(a > 0){
            if(currentString.size() < 2 || !(currentString.back()=='a' && currentString[currentString.size()-2]=='a')){
                dfs(a-1,b,c,currentString + "a", dp);
            }
        }

        if(b > 0){
            if(currentString.size() < 2 || !(currentString.back()=='b' && currentString[currentString.size()-2]=='b')){
                dfs(a,b-1,c,currentString + "b", dp     );
            }
        }

        if(c > 0){
            if(currentString.size() < 2 || !(currentString.back()=='c' && currentString[currentString.size()-2]=='c')){
                dfs(a,b,c-1,currentString + "c", dp);
            }
        }
    }

    string longestDiverseString(int a,int b,int c){
        vector<vector<vector<int>>> dp(a+1, vector<vector<int>>(b+1, vector<int>(c+1, -1)));
        dfs(a,b,c,"", dp);
        return res;
    }
};