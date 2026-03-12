#include<bits/stdc++.h>
using namespace std;

class Solution {
public:

    int dfs(int idx, vector<int>& price,vector<vector<int>>& special,vector<int>& needs) {

        int normalCost = 0;
        for(int i = 0; i < needs.size(); i++) {
            normalCost += needs[i] * price[i];
        }
        if(idx == special.size())
            return normalCost;

        int notTake = dfs(idx + 1, price, special, needs);

        bool possible = true;
        for(int j = 0; j < needs.size(); j++) {
            if(needs[j] < special[idx][j]) {
                possible = false;
                break;
            }
        }

        int take = INT_MAX;

        if(possible) {
            for(int j = 0; j < needs.size(); j++) {
                needs[j] -= special[idx][j];
            }

            take = special[idx].back() +
                   dfs(idx, price, special, needs);
            for(int j = 0; j < needs.size(); j++) {
                needs[j] += special[idx][j];
            }
        }

        return min(take, notTake);
    }

    int shoppingOffers(vector<int>& price,
                       vector<vector<int>>& special,
                       vector<int>& needs) {

        return dfs(0, price, special, needs);
    }
};