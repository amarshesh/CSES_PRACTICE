#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int maxAns = 0;
    void backtracking(vector<int>& nums, unordered_map<int, int>& freq, int idx, int & score) {
        if( idx == nums.size()){
            maxAns = max(maxAns, score);
            return;
        }
        for( int i = 1; i <= nums.size()/2; i++){
            for( int j = idx; i < nums.size(); j ++){
                if( freq.find( nums[i]) == freq.end()){
                    score += i * __gcd(nums[j], nums[i]);
                    freq[nums[i]] = 1;
                    backtracking(nums, freq, idx + 1, score);
                    score -= i * __gcd(nums[idx], nums[i]);
                    freq.erase(nums[i]);
                }
            }
        }
        return ;
    }
    int maxScore(vector<int>& nums) {
        unordered_map<int, int> freq;
        backtracking( nums, freq, 0, 0);
        return maxAns;
    }
};
