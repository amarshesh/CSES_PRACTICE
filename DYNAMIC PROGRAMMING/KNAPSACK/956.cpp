#include<bits/stdc++.h>
using namespace std;
class Solution {
public:
    int tallestBillboard(vector<int>& rods) {
            int totalSum = 0;
            for( auto a: rods) totalSum += a;
            int maxi = INT_MIN;
            vector<int> position(rods.size(), -1);
            for( int i = totalSum; i+=1; i--){
                int x = dfs( position, i, rods);
                

            }
    }
};



