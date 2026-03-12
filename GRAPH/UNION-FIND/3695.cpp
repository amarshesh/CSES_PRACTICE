#include<bits/stdc++.h>
using namespace std;
class Solution {
public:
    long long maxAlternatingSum(vector<int>& nums, vector<vector<int>>& swaps) {
        
        for( auto a: swaps){
            int first = a[0];
            int second = a[1];
            if(( first %2 ==0 and second %2 !=0 ) and ( nums[second] > nums[first]) ){
                swap( nums[second], nums[first]);

            }else if( ( first%2 !=0 and second %2 ==0 ) and ( nums[first] > nums[second]) ){
                swap( nums[second], nums[first]);
            }
        }
        long long oddSum = 0;
        long long evenSum = 0;
        for( int i = 0; i < nums.size(); i ++){
            if( i %2 == 0) evenSum += nums[i];
            else oddSum += nums[i];
        }
        return evenSum - oddSum;
    }
};