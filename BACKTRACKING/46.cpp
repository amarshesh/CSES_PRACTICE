#include<bits/stdc++.h>
using namespace std;
class Solution {
public:

    void backtracking( int index, vector<int> nums, vector<int> & res, vector<vector<int>> &ans , vector<bool> & used){
        if( index == nums.size()){
            ans.push_back( res );
            return ;
        }
        for( int i = 0; i < nums.size(); i ++){
            if( used[i]) continue;
            else{
                used[i] = true;
                res.push_back( nums[i]);
                backtracking( index +1 , nums, res, ans, used);
                res.pop_back();
                used[i] = false;
            }
        }
        return ;
    }
    vector<vector<int>> permute(vector<int>& nums) {
        vector<vector<int>> ans;
        int index = 0;
        vector<int> res; 
        vector<bool> used(nums.size() +1, false);
        backtracking(index, nums, res, ans, used);
        return ans;
    }
};

