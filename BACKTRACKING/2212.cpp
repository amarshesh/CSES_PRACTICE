#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int maxSum = 0;
    vector<int> temp;
    void backtracking(vector<int>& aliceArrows, int & numArrows, int index, int & totalSum, vector<int> & ans){
        if (index == 12) {
            if (totalSum > maxSum) {
                maxSum = totalSum;
                temp = ans;
                temp[0] += numArrows;   // dump leftover
            }
            return;
        }
        // skip the current index
        backtracking(aliceArrows, numArrows, index+1, totalSum, ans);

        // take the current index
        if( index < 12 && numArrows >= aliceArrows[index]+1){
            int cost = aliceArrows[index]+1;
            ans[index] = cost;
            numArrows -= cost;
            totalSum += index;
            backtracking(aliceArrows, numArrows, index+1, totalSum, ans);
            ans[index] = 0;
            numArrows += cost;
            totalSum -= index;
        }
        return ;
    }
    vector<int> maximumBobPoints(int numArrows, vector<int>& aliceArrows) {
        int totalSum = 0;
        vector<int> ans(12,0);
        vector<int> temp(12,0);
        backtracking( aliceArrows, numArrows, 0, totalSum, ans);
        cout<<maxSum;
        return temp;
    }
};
