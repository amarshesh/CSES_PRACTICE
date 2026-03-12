#include<bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<int> rotateElements(vector<int>& nums, int k) {
        vector<int> positive;
        for (int i = 0; i < nums.size(); i++) {
            if (nums[i] >= 0) {
                positive.push_back(nums[i]);
            }
        }
        if(positive.size() == 0 ) return nums;
        rotate(positive.begin(), positive.begin() + (k % positive.size()), positive.end());
        int j = 0;
        for( int i = 0; i< nums.size(); i ++){
            if( nums[i] >=0){
                nums[i] = positive[j];
                j++;
            }
        }  
        positive.clear();
        return nums;
    }
};