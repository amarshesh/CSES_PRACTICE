#include<bits/stdc++.h>
using namespace std;

class Solution {
public:
    int miniFinal = INT_MAX;
    vector<int> ansFinal;
    void backtracking(vector<int> &ans, int n, int k, int factor){
        if(k < 0) return;
        if(k == 1){
            if(n >= factor){
                ans.push_back(n);
                int diff = ans.back() - ans.front();
                if(diff < miniFinal){
                    miniFinal = diff;
                    ansFinal = ans;
                }
                ans.pop_back();
            }
            return;
        }

        for(int i = factor; i * i <= n; i++){
            if(n % i == 0){
                ans.push_back(i);
                backtracking(ans, n/i, k-1, i);
                ans.pop_back();
            }
        }
    }
    vector<int> minDifference(int n, int k){
        vector<int> ans;
        backtracking(ans, n, k, 1);
        return ansFinal;
    }
};
