#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    string maximumXor(string s, string t) {
        
        int n = s.size();
        int zerocount = 0;
        int onecount = 0;

        for(int i = 0; i < n; i++){
            if(t[i] == '0') zerocount++;
            else onecount++;
        }

        string ans = "";

        for(int i = 0; i < n; i++){
            if(s[i] == '0'){
                if(onecount > 0){
                    ans += '1';
                    onecount--;
                } else {
                    ans += '0';
                    zerocount--;
                }
            } 
            else { 
                if(zerocount > 0){
                    ans += '1';
                    zerocount--;
                } else {
                    ans += '0';
                    onecount--;
                }
            }
        }

        return ans;
    }
};