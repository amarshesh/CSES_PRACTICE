#include <bits/stdc++.h>
using namespace std;
class Solution
{
public:
    int maxiSize = INT_MIN;
    void dfs(vector<string> &vs, unordered_map<char, int> &mp, int idx, vector<string> &res)
    {
        if (idx == vs.size())
        {
            int total = 0;
            for (auto &s : res)
                total += s.size();

            maxiSize = max(maxiSize, total);
        }
        bool flag = true;
        for (auto c : vs[idx])
        {
            if (mp.find(c) != mp.end())
            {
                flag = false;
                break;
            }
        }
        if (flag)
        {
            for (auto c : vs[idx])
                mp[c] = 1;
            int oldSize = res.size();
            res.push_back(vs[idx]);
            dfs(vs, mp, idx + 1, res);
            res.pop_back();
            for (auto c : vs[idx])
                mp.erase(c);
        }
        dfs(vs, mp, idx + 1, res);
    }
    int maxLength(vector<string> &arr)
    {

        unordered_map<char, int> mp;
        vector<string> res;
        dfs(arr, mp, 0, res);
        return maxiSize;
    }
};

// int main(){
//     Solution s;
//     vector<string> vs = {"un","iq","ue"};
//     cout<<s.maxLength(vs)<<endl;
//     return 0;
// }