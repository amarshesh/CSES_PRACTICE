#include<bits/stdc++.h>
using namespace std;

class Solution {
public:
    
    void backtrack( int n, string & current, bool flag, vector<string> & ans){
        if(  n == 0 ){
            ans.push_back(current);
            return;
        }
        if( flag== false){
            current.push_back('0');
            backtrack(n-1, current, true, ans);
            current.pop_back();
            current.push_back('1');
            backtrack(n-1, current, false, ans);
            current.pop_back();
        }
        else{
            current.push_back('1');
            backtrack(n-1, current, false, ans);
            current.pop_back();
        }
    }
    vector<string> validStrings(int n) {  
        string current;  
        vector<string> ans;
        backtrack(n, current, false, ans);
        return ans;
    }
};
int main(){

}