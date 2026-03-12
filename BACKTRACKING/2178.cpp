#include<bits/stdc++.h>
using namespace std;

class Solution {
public:
    vector<long long> finalAns;
    int finalSize = 0;

    void backtracking(long long finalsum, long long start, vector<long long> &ans,long long currSum) {
        if (currSum > finalsum) return;  
        if (currSum == finalsum) {  
            if (ans.size() > finalSize) {
                finalSize = ans.size();
                finalAns = ans;
            }
            return;
        }
        for (long long i = max(2LL, start); i <= finalsum; i += 2) {
            ans.push_back(i);
            backtracking(finalsum, i + 2, ans, currSum + i);
            ans.pop_back();
        }
    }
    vector<long long> maximumEvenSplit(long long finalSum) {

        if (finalSum % 2 != 0) return {};

        vector<long long> ans;
        backtracking(finalSum, 2, ans, 0);

        return finalAns;
    }
};
