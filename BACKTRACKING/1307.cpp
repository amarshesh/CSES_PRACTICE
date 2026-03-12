#include <bits/stdc++.h>
using namespace std;

class Solution
{
public:
    int backtracking(vector<pair<char, int>> &res,
                 vector<string> &words,
                 string &result,
                 int idx,
                 vector<int> &charmp,
                 vector<bool> &used)
{
    if (idx == res.size())
    {
        long long left = 0;
        for (auto &word : words)
        {
            long long num = 0;
            for (auto &ch : word)
                num = num * 10 + charmp[ch - 'A'];
            left += num;
        }

        long long right = 0;
        for (auto &ch : result)
            right = right * 10 + charmp[ch - 'A'];

        return left == right;
    }

    char curr = res[idx].first;

    for (int d = 0; d <= 9; d++)
    {
        if (used[d]) continue;

        // leading zero check
        bool leading = false;
        for (auto &w : words)
            if (w[0] == curr && d == 0 && w.size() > 1)
                leading = true;

        if (result[0] == curr && d == 0 && result.size() > 1)
            leading = true;

        if (leading) continue;

        charmp[curr - 'A'] = d;
        used[d] = true;

        if (backtracking(res, words, result, idx + 1, charmp, used))
            return 1;

        charmp[curr - 'A'] = -1;
        used[d] = false;
    }

    return 0;
}

    bool isSolvable(vector<string> &words, string result)
    {
        vector<pair<char, int>> res;
        unordered_set<char> st;

        for (auto &s : words)
            for (auto &c : s)
                if (!st.count(c))
                {
                    st.insert(c);
                    res.push_back({c, -1});
                }

        for (auto &c : result)
            if (!st.count(c))
            {
                st.insert(c);
                res.push_back({c, -1});
            }

        if (res.size() > 10)
            return false;

        vector<int> charmp(26, -1);
        vector<bool> used(10, false);

        return backtracking(res, words, result, 0, charmp, used);

    }
};

