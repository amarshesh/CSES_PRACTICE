#include<bits/stdc++.h>
using namespace std;
class Solution {
public:
    int longestSubsequence(vector<int>& arr, int difference) {
      
         unordered_map<int, int> mp;
         int ans = 0;
         for( auto a: arr){
            mp[a] = mp[a - difference] + 1;
            ans = max(ans, mp[a]);
         }
         return ans;
    }
};
