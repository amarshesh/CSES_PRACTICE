#include<bits/stdc++.h>
using namespace std;
class Solution {
public:
    int minPairSum(vector<int>& nums) {
        sort( nums.begin(), nums.end() );
        int maxSum = INT_MIN;
        int n = nums.size();
        int i = 0;
        int j = n - 1;
        while( i < j ){
            int currentSum = nums[i] + nums[j];
            maxSum = max( maxSum, currentSum );
            i++;
            j--;
        }
        return maxSum;
    }
};