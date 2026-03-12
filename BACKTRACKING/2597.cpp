#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int dfs( vector<int> & nums, int i, unordered_map<int, int> & count, int k  ){
        if( i == nums.size()) return 0;
        // meko lena hia 
        int value = nums[i];
        int ans = 0;
        if( count.find(value+k) == count.end() or count.find(value - k ) == count.end()){
            count[value] = 1;
            ans = 1 + dfs( nums, i + 1, count, k);
        }
        else 
        ans = dfs( nums, i+1, count, k );
        return ans;

    }
    int beautifulSubsets(vector<int>& nums, int k) {
        
        int totalCount = 0;

        for(int i = 0; i < nums.size(); i++){
            unordered_map<int, int> count;
            count[i] = 1;
            totalCount += dfs( nums, i, count, k);
        }
        return totalCount;
    }
};

int main(){

}