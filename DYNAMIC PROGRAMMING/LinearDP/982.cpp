#include<bits/stdc++.h>
using namespace std;
class Solution {
public:
    int countTriplets(vector<int>& nums) {
        unordered_map<int, int> mp;
        for( int i = 0 ; i< nums.size(); i ++){
            for( int j = 0 ; j < nums.size(); j ++){
                mp[nums[i] & nums[j]]++;
            }
        }
        int ans = 0;
        for( int i = 0 ; i < nums.size(); i ++){
            for( auto & it : mp){
                if( (nums[i] & it.first) == 0 ){
                    cout << nums[i] << " " << it.first << " " << it.second << endl;
                    ans += it.second;
                }
            }
        }
        return ans;
    }
};

