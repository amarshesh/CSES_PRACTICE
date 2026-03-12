#include <bits/stdc++.h> 
using namespace std;
class Solution {
public:
    bool oneBitDiff(int a, int b) {
        int x = a ^ b;
        return x && !(x & (x - 1));
    }

    bool backtracking(vector<int>& res,
                      vector<int>& ans,
                      int start,
                      unordered_map<int,int>& mp) {

        if (ans.size() == res.size()) {
            return oneBitDiff(ans.back(), start);
        }

        for (int i = 0; i < res.size(); i++) {
            if (mp.count(res[i])) continue;
            if (oneBitDiff(ans.back(), res[i])) {
                ans.push_back(res[i]);
                mp[res[i]] = 1;
                if (backtracking(res, ans, start, mp))
                    return true;
                ans.pop_back();
                mp.erase(res[i]);
            }
        }
        return false;
    }

    vector<int> circularPermutation(int n, int start) {

        vector<int> res;
        for (int i = 0; i < (1 << n); i++)
            res.push_back(i);

        vector<int> ans;
        unordered_map<int,int> mp;

        ans.push_back(start);
        mp[start] = 1;

        backtracking(res, ans, start, mp);

        return ans;
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, start;
    if (!(cin >> n >> start)) return 0;

    Solution s;
    vector<int> ans = s.circularPermutation(n, start);
    for (size_t i = 0; i < ans.size(); i++) {
        if (i) cout << ' ';
        cout << ans[i];
    }
    cout << "\n";
    return 0;
}
