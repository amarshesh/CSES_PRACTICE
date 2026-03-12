#include<bits/stdc++.h>
using namespace std;
class Solution {
public:
    bool isIncreasing(string s){
        for(int i = 1; i < s.size(); i++){
            if(s[i] < s[i-1]) return false;
        }
        return true;
    }
    int minOperations(string s) {
        if(isIncreasing(s)) return 0;
        int n = s.size();
        string fromEnd = s.substr(0, n-1);
        if(isIncreasing(fromEnd)) return 1;
        string fromStart = s.substr(1);
        if(isIncreasing(fromStart)) return 2;
        return -1;
    }
};