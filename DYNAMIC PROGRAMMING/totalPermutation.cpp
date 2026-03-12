#include <bits/stdc++.h>
using namespace std;



class Solution {
    public:
    void permutation(vector<int> &vs, unordered_map<int, int> &freq, vector<int> &ds, vector<vector<int>> &ans)
    {
    if (ds.size() == vs.size())
    {
        ans.push_back(ds);
        return;
    }
    for (int i = 0; i < vs.size(); i++)
    {
        if (freq[i] == 0)
        {
            ds.push_back(vs[i]);
            freq[i] = 1;
            permutation(vs, freq, ds, ans);
            ds.pop_back();
            freq[i] = 0;
        }
    }
}

}

int main()
{
    int n;
    cin >> n;
    vector<int> vs;
    for (int i = 0; i < n; i++)
    {
        int ele;
        cin >> ele;
        vs.push_back(ele);
    }

    unordered_map<int, int> freq;
    for (int i = 0; i < n; i++)
        freq[i] = 0;

    vector<int> ds;
    vector<vector<int>> ans;

    // sahi order me pass karo
    permutation(vs, freq, ds, ans);
    int count = 0;
    for (auto &a : ans)
    {
        bool Yes = true;
        for (int i = 1; i <= a.size(); i++)
        {
            if (i % a[i - 1] != 0 and a[i - 1] % i != 0)
            {
                Yes = false;
            }
        }
        if (Yes)
            count++;
    }
    cout << count << endl;
}
