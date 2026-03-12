#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    int dfs(int index,
            bool prevSwapped,
            vector<int>& nums1,
            vector<int>& nums2,
            vector<vector<int>>& dp) {

        if(index == nums1.size()) return 0;

        if(dp[index][prevSwapped] != -1)
            return dp[index][prevSwapped];
        int px, py;
        if(prevSwapped) {
            px = nums2[index-1];
            py = nums1[index-1];
        } else {
            px = nums1[index-1];
            py = nums2[index-1];
        }
        int ans = INT_MAX;
        int cx = nums1[index];
        int cy = nums2[index];
        if(cx > px && cy > py) {
            ans = min(ans,
                      dfs(index + 1, false, nums1, nums2, dp));
        }
        if(cx > py && cy > px) {
            ans = min(ans,
                      1 + dfs(index + 1, true, nums1, nums2, dp));
        }

        return dp[index][prevSwapped] = ans;
    }

    int minSwap(vector<int>& nums1, vector<int>& nums2) {
        int n = nums1.size();
        vector<vector<int>> dp(n, vector<int>(2, -1));
        int noSwap = dfs(1, false, nums1, nums2, dp);
        vector<vector<int>> dp2(n, vector<int>(2, -1));
        int swapFirst = 1 + dfs(1, true, nums1, nums2, dp2);
        return min(noSwap, swapFirst);
}
};