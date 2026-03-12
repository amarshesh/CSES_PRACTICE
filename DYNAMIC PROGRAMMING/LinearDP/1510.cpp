
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    bool dfs(int n){
        if( n == 0) return false;
        for( int i = 1; i <=n; i++){
            if( sqrt(i) * sqrt  (i) == i){
                if( dfs( n - i) == false) return true;
            }
        }
        return false;
    }
    bool winnerSquareGame(int n) {
        return dfs( n);
    }
};
