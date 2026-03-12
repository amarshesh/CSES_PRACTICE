#include<bits/stdc++.h>
using namespace std;
class Solution {
public:
    int numTrees(int n) {
        vector<int> dp( n + 1, 0);

        dp[0] = 1;
        dp[1] = 1;
        for( int i = 1; i <= n; i++){
            int total = 0;
            for( int j = 0; j < i; j++){
                int left = dp[j];
                int right = dp[i - j - 1];
                total += left * right;
                
            }
            dp[i] = total;
        }
        return dp[n];
    }
};