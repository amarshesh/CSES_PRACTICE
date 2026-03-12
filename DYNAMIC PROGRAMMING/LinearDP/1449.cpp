#include<bits/stdc++.h>
using namespace std;
class Solution {
public:
    string ans = "";
    string dfs(vector<int>& cost, int target, string str, vector<string>& dp){
        if( target < 0  ) return "";
        if( target == 0) return "0";
        
        if( dp[target] != "*" ) return dp[target];
        for( int i = 8; i >=0; i--){
            if( target - cost[i] < 0 ) continue;
            string temp = dfs( cost, target - cost[i], str + to_string(i+1), dp );
            if( temp == "0" ) temp = "";
            if( temp != "" && temp.size() + 1 > ans.size() ) ans = to_string(i+1) + temp;
            else if( temp != "" && temp.size() + 1 == ans.size() ) ans = max( ans, to_string(i+1) + temp );
        }
        return dp[target] = ans;
    }
    string largestNumber(vector<int>& cost, int target) {
        vector<string> dp( 50001, "*") ;
        dfs( cost, target,"", dp );
        if( ans == "") return "0";
        return ans;
    }
};