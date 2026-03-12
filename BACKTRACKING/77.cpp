#include<bits/stdc++.h>
using namespace std;
class Solution {
public:
    void backtrack(vector<vector<int>> & ans, int n, int k, int index , vector<int> & res, vector<int> & nums){
        if( res.size() == k ){
            ans.push_back( res );
            return ;
        }

        for( int i = index; i < nums.size(); i ++){
            res.push_back( nums[i]);
            backtrack( ans, n, k, i + 1, res, nums);
            res.pop_back();
        }
        return ; 
        
    }
    vector<vector<int>> combine(int n, int k) {
        vector<vector<int>> ans;
        vector<int> nums;
        for( int i= 0; i < n; i ++){
            nums.push_back( i + 1 );
        }
        int index = 0;
        vector<int> res;
        backtrack( ans, n, k, index , res, nums);
        return ans;
    }
};