#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int maxLen = INT_MIN;
    bool backtracking(string & s, int ind, unordered_map<string, int>& mp){
        if( ind == s.size()){

        }
        string temp = "";
        int k = 0;
        for( int i = ind; i < s.size(); i ++){
            temp += s[i];
            if( mp.find(temp) == mp.end()){
                mp[temp] ++;
                backtracking( s, i+1, mp);
                mp[temp]--;
            }else{
                k = i;
                while( mp.find( temp) == mp.end() and k < s.size()){
                    temp += s[k];
                    k++;
                }
                mp[temp]++;
                backtracking( s, k, mp);
                mp[temp]--;
            }
        }


    }
    int maxUniqueSplit(string s) {
        unordered_map<string, int> mp;
        backtracking(s, 0, mp);
        
    }
};


