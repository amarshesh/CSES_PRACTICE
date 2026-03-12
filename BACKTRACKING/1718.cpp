#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    bool backtraking(int index, int n, vector<int> &used, vector<int> &ans){
        
        if( index == ans.size()) return true;
        if( ans[index] != 0){
            return backtraking( index + 1, n, used, ans);
        }
        for( int i = n; i >0; i --){
                if( used[i]) continue;
                if(i == 1 ){
                    ans[index] = 1;
                    used[i] = 1;
                    if( backtraking( index + 1, n, used, ans)) return true;
                    used[i] = 0;
                }else {
                    if( index + i < ans.size() and ans[index] == 0 and ans[index + i] == 0 )
                    ans[index] = ans[index + i] = i;
                    used[i] = 1;
                    if( backtraking( index + 1, n, used, ans)) return true;
                    used[i] = 0;
                    ans[index] = ans[index + i] = 0;
                }
        }
        return false;
    }
    vector<int> constructDistancedSequence(int n) {
        vector<int> ans( 2 * n - 1, 0);
        vector<int> used(n + 1, 0);
        backtraking( 0, n, used, ans);
        return ans;
        

    }
};

int main(){

}