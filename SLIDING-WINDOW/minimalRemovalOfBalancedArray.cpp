#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    int binarySearch(int val, vector<int> &nums, int k) {
        int start = 0, end = nums.size() - 1;
        int result = start;
        while (start <= end) {
            int mid = start + (end - start) / 2;
            if (nums[mid] <= 1LL * val * k) {
                result = mid;
                start = mid + 1;
            } else {
                end = mid - 1;
            }
        }
        return result;
    }

    int minRemoval(vector<int>& nums, int k) {
        sort(nums.begin(), nums.end());
        int n = nums.size();

         int j = 0;
        int mini = INT_MAX;
        for( int i = 0; i< n; i ++){
            
            while( j < n and nums[j]  <= 1LL * k * nums[i]){
                j++;
            }
            int keep = j - i;
            int remove = n - keep;
            mini = min( remove, mini);
        }
        // int mini = INT_MAX;

        // for (int i = 0; i < n; i++) {
        //     int index = binarySearch(nums[i], nums, k);
        //     mini = min(mini, n - (index - i + 1));
        // }
        return mini;
    }
};

int main() {
    Solution s;
    vector<int> nums = {1,2,9,6};
    int k = 3;
    cout << s.minRemoval(nums, k) << endl;
    return 0;
}
