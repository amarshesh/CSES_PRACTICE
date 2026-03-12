#include<bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<string> result;
    void backtracking( string & res, string & s, int n, int prev){
        if (res.size() == n){
            result.push_back( res );
            return ;
        }
            for( int j = 0; j< s.size(); j++){
                if( j != prev){
                    res+= s[j];
                    backtracking( res, s, n, j);
                    res.pop_back();
                }
            }
    }

    string getHappyString(int n, int k) {
        string temp = "abc";
        string res1 = "";
        int prev = -1;
        int idx = 0;
        backtracking( res1, temp, n, prev);
        if( result.size() < k ) return "";
        else return result[k-1];
    }
};