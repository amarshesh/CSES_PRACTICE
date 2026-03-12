#include<bits/stdc++.h>
using namespace std;
class Solution {
public:
    int maxDiff = INT_MAX;

    void solve(int i, vector<int>& nums, int k, vector<int>& curr) {
        if (k == 0) {
            maxDiff = min(maxDiff, curr.back() - curr.front());
            return;
        }
        if (i == nums.size()) return;
        if (nums.size() - i < k) return;
        curr.push_back(nums[i]);
        solve(i + 1, nums, k - 1, curr);
        curr.pop_back();
        solve(i + 1, nums, k, curr);
    }

    int minimumDifference(vector<int>& nums, int k) {
        sort(nums.begin(), nums.end());
        vector<int> curr;
        solve(0, nums, k, curr);
        return maxDiff;
    }
};

int main() {
    Solution sol;
    vector<int> nums = {9, 4, 1, 7};
    int k = 2;
    cout << sol.minimumDifference(nums, k) << endl;
    return 0;
}