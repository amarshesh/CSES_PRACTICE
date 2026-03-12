#include<bits/stdc++.h>
using namespace std;
class Solution {
public:
    int maxSum = 0;
    void dfs( int index, vector<int> & nums, int  total, vector<int> & dp){
        if( index >= nums.size()) {
            if( total % 3 == 0 ) {
            maxSum = max( maxSum, total);
            }
            return ;
        }
        if( dp[index] != -1) return;
        dp[index] = total;
        dfs(index + 1, nums, total + nums[index], dp);
        dfs(index + 1, nums, total, dp);

    }
    int maxSumDivThree(vector<int>& nums) {
        vector<int> dp( nums.size() + 1, -1);
        dfs(0, nums, 0, dp);
        return maxSum;
    }
};

