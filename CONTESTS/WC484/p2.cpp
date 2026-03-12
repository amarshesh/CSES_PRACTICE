#include<bits/stdc++.h>
using namespace std;
class Solution {
public:
    int maxCapacity(vector<int>& costs, vector<int>& capacity, int budget) {
        
        vector<pair<double, int>> ratio;
        for( int i = 0; i < costs.size(); i++){
            double val = costs[i] / capacity[i];
            ratio.push_back( {val, i});
        }
        sort( ratio.begin(), ratio.end());
        
        int count = 0;
        int j = 0;
        int total = 0;
        while(j < costs.size()){
            if( total+ ratio[j].second < budget and count < 3){
                    count ++;
                    total += ratio[j].second;
            }
            if( count  == 2 ) break;
            j++;
        }
        return total;
    }
};

int main(){
    Solution sol;
    vector<int> cap = {};
    vector<int> cost = {};
    int budget = INT_MIN;
    sol.maxCapacity(cost,);
}