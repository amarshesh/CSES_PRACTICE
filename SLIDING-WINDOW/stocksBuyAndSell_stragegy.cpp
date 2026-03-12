#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    long long maxProfit(vector<int>& prices, vector<int>& strategy, int k) {
        int n = prices.size();
        if (n == 0 || k > n) return 0;

   
        vector<long long> prefix(n);
        prefix[0] = 1LL * strategy[0] * prices[0];
        for (int i = 1; i < n; i++) {
            prefix[i] = prefix[i - 1] + 1LL * strategy[i] * prices[i];
        }

        long long maxProfit = prefix[n-1];

        for (int i = 0; i + k <= n; i++) {
            int mid = i + k / 2;

            long long leftPrefix = (i > 0 ? prefix[i - 1] : 0);
            long long rightPrefix = prefix[n - 1] - prefix[i + k - 1];

           
            long long modified = 0;
            for (int j = mid; j < i + k; j++) {
                modified += 1LL * prices[j]; 
            }

    
            long long total = leftPrefix + modified + rightPrefix;
            maxProfit = max(maxProfit, total);
        }

        return maxProfit;
    }
};

int main() {
    Solution s;
    vector<int> prices = {5,4,3};
    vector<int> strategy = {1,1,0};
    int k = 2;

    cout << s.maxProfit(prices, strategy, k) << endl;
    return 0;
}
