#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    long long count = 0;
    void dfs( vector<int> & nums, int i, long long k, long long product){
        if (i == nums.size()) {
            if (product == k) count++;
            return;
        }
        if( product * nums[i] < k ){
            dfs( nums, i + 1, k, product * nums[i] );
        }
        if( product / nums[i] > k ){
            dfs( nums, i + 1, k, product / nums[i]  );
        }
        dfs( nums, i + 1, k, product );
        
    }
    int countSequences(vector<int>& nums, long long k) {
        string res = "";
        dfs( nums,0, k, 1);
        return count;
    }
};


int main(){
    return 1;
}