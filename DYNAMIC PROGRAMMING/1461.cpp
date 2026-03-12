#include<bits/stdc++.h>
using namespace std;
class Solution {
public:
    bool foundAll = true;
    unordered_set<int> present;

    void dfs(string current, int k) {
        if (!foundAll) return;

        if (current.size() == k) {
            int val = stoi(current, nullptr, 2);
            if (!present.count(val))
                foundAll = false;
            return;
        }

        dfs(current + "0", k);
        dfs(current + "1", k);
    }

    bool hasAllCodes(string s, int k) {
        int n = s.size();
        if (n < k) return false;

        present.clear();

        int mask = (1 << k) - 1;
        int num = 0;

        for (int i = 0; i < n; i++) {
            num = ((num << 1) & mask) | (s[i] - '0');
            if (i >= k - 1)
                present.insert(num);
        }

        foundAll = true;
        dfs("", k);

        return foundAll;
    }
};