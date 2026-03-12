#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    int minLength(vector<int>& nums, int k) {
        unordered_map<int,int> countMap;
        int distinctSum = 0;
        int ans = INT_MAX;
        for (int j = 0; j < nums.size(); j++) {
            countMap[nums[j]]++;
            if (countMap[nums[j]] == 1) {
                distinctSum += nums[j];
            }
            while (distinctSum >= k) {
                ans = min(ans, j - i + 1);
                countMap[nums[i]]--;
                if (countMap[nums[i]] == 0) {
                    distinctSum -= nums[i];
                }
                i++;
            }
        }
        return ans == INT_MAX ? -1 : ans;
    }
};
