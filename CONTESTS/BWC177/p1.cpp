#include<bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<int> minDistinctFreqPair(vector<int>& nums) {
        map<int, int> freq;
        for (int num : nums) {
            freq[num]++;
        }
        int first = -1;
        int second = -1;
        int secondElement = -1;
        vector<int> ans;
        for( auto a: freq){
            cout<< a.first<<" "<<a.second<<endl;    
        }
        for( auto a: freq){
            if( first != a.second ){
                ans.push_back(a.first);
                first = a.second;
            }
        }
        for( auto a: ans){
            cout<<a<<" ";
        }
        return {ans[0], ans[1]};
    }
};