#include <bits/stdc++.h>
using namespace std;

class Solution {
public:

    vector<vector<int>> getValidSubsets(int n) {
        vector<vector<int>> result;

        for (int mask = 1; mask < (1 << 9); mask++) {
            int sum = 0;
            int oddCount = 0;
            vector<int> subset;

            for (int d = 1; d <= 9; d++) {
                if (mask & (1 << (d - 1))) {
                    sum += d;
                    subset.push_back(d);
                    if (d % 2 == 1) oddCount++;
                }
            }

            if (sum != n) continue;

            if ((n % 2 == 0 && oddCount == 0) ||
                (n % 2 == 1 && oddCount == 1)) {
                result.push_back(subset);
            }
        }

        return result;
    }

    long long specialPalindrome(long long n) {

        int len = to_string(n).size();
        long long best = LLONG_MAX;

        for (int L = len; L <= 45; L++) {

            auto subsets = getValidSubsets(L);

            for (auto digits : subsets) {

                string half = "";
                string center = "";

                sort(digits.begin(), digits.end());

                for (int d : digits) {
                    for (int i = 0; i < d / 2; i++)
                        half += char('0' + d);

                    if (d % 2 == 1)
                        center = char('0' + d);
                }

                sort(half.begin(), half.end());

                do {
                    string right = half;
                    reverse(right.begin(), right.end());

                    string full = half + center + right;

                    long long val = stoll(full);

                    if (val > n && val < best)
                        best = val;

                } while (next_permutation(half.begin(), half.end()));
            }

            if (best != LLONG_MAX)
                return best;
        }

        return -1;
    }
};
