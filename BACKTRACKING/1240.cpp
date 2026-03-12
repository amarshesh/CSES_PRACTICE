#include<bits/stdc++.h>
using namespace std;

class Solution {
public:
    int miniSIze = INT_MAX;
    void dfs( int n, int m ){
        if( m == 0 or n == 0){
            miniSIze = min(miniSIze, max(n, m));
            return;
        }
       
        for( int i = min(n, m); i > 0; i--){
            dfs( n - i, m - i);
        }
    }
    int tilingRectangle(int n, int m) {
        
        dfs( n, m);
        return miniSIze;
    }
};


int main(){
    Solution s;
    int n, m;
    cin >> n >> m;
    cout << s.tilingRectangle(n, m) << endl;
    return 0;
}