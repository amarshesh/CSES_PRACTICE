#include <bits/stdc++.h>
using namespace std;
class Solution
{
private:
    unordered_map<string, bool> memo;

public:
     bool isValid(string str){
        if(str[0]=='0'){
            return false;
        }
        
        int val = 0;
        for(int i=0;i<str.length();i++){
            val *=2;
            val += (str[i]=='1' ?1:0);
        }
        int curr = 1;
        while(curr<=val){
            if(curr == val){
                return true;
            }
            curr *=5;
        }
        return false;
    }
    int solve( string & s){
        if( s.size() == 0 ) return 0;   
        int ans = 20;
       for (int i = 1; i <= s.size(); i++) {
            string left = s.substr(0, i);
            string right = s.substr(i);
            if( isValid(left) ){
                ans = min(ans, 1 + solve(right));
            }
        }
        return ans;
    }
    int minimumBeautifulSubstrings(string s)
    {
        int n = s.size();
        int ans = solve(s);
        if(ans >15  )return -1;
        return ans;
    }
};

