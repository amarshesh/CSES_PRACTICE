#include<bits/stdc++.h>
using namespace std;
class Solution {
public:
int best = 0;
    int helper( vector<int>& nums1, vector<int> & nums2, int i, int j, vector<vector<int>> &dp ){
        if( i >= nums1.size() || j >= nums2.size() ) return 0;
        if( dp[i][j] != -1 ) return dp[i][j];
        if(nums1[i] == nums2[j]){
            dp[i][j] = 1 + helper(nums1, nums2, i+1, j+1, dp);
            best = max(best, dp[i][j]);
        }
        else{
            dp[i][j] = 0;
        }
        return dp[i][j];
    }
    int findLength(vector<int>& nums1, vector<int>& nums2) {
        int n = nums1.size();

        vector<vector<int>> dp(n, vector<int>(n, -1));
        return helper( nums1, nums2, 0, 0, dp);

    }
};