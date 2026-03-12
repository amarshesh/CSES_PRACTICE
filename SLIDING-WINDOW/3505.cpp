#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    int findMedian(vector<int> &arr) {
        sort(arr.begin(), arr.end());
        int n = arr.size();
        if (n % 2 == 1) return arr[n / 2];
        return (arr[n / 2 - 1] + arr[n / 2]) / 2;
    }

    long long findTotalOperation(vector<int> &arr, int median) {
        long long total = 0;
        for (int num : arr) total += abs(num - median);
        return total;
    }

    long long dfs(vector<pair<long long,int>>& subs, int i, int k, int x, vector<vector<long long>>& memo) {
        int n = subs.size();
        if (k == 0) return 0;
        if (i >= n) return LLONG_MAX / 2; 
        if (memo[i][k] != -1) return memo[i][k];
        long long skip = dfs(subs, i + 1, k, x, memo);
        long long take = LLONG_MAX / 2;
        long long next = dfs(subs, i + x, k - 1, x, memo);
        if (next != LLONG_MAX / 2) take = subs[i].first + next;
        return memo[i][k] = min(skip, take);
    }

    long long minOperations(vector<int>& nums, int x, int k) {
        int n = nums.size();
        long long prefix = 0;
        vector<int> temp;
        vector<pair<long long, int>> subs; 
        for( int j = 0; j< x; j++){
            prefix+= nums[j];
            temp.push_back( nums[j] );
        }
        int median = findMedian( temp );
        long long maxEle = findTotalOperation (temp, median);
        subs.push_back( { maxEle, 0});

        for (int i = x; i <= n - x; i++) {  // ttal n*logN + n*n; ==== n*n hoga total 
            prefix += nums[i];
            prefix -= nums[i-x];
            temp.erase( temp.begin());
            temp.push_back( nums[i]);
            int median = findMedian( temp ); // log n 
            long long maxEle = findTotalOperation( temp, median); // n
            subs.push_back({ maxEle, i});
           
        }
        vector<vector<long long>> memo(subs.size(), vector<long long>(k + 1, -1));
        long long ans = dfs(subs, 0, k, x, memo);
        if (ans >= LLONG_MAX / 2) return -1;  
        return ans;
    }
};
