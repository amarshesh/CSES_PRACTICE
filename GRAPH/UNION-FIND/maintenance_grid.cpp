#include <bits/stdc++.h>
using namespace std;
class DSU
{
    vector<int> parent, rank;

public:
    DSU(int n)
    {
        parent.resize(n + 1);
        rank.resize(n, 0);
        for (int i = 0; i <= n; i++)
        {
            parent[i] = i;
        }
    }

    int findParent(int node)
    {
        if (node == parent[node])
        {
            return node;
        }
        else
            return parent[node] = findParent(parent[node]);
    }

    void UnionByRank(int u, int v)
    {
        int u_parent_u = findParent(u);
        int u_parent_v = findParent(v);

        if (u_parent_u == u_parent_v)
        { // since ultimate parent are same..
            return;
        }
        if (rank[u_parent_u] > rank[u_parent_v])
        { // jishka kam hai rank udhke parent me add karo
            parent[u_parent_v] = u_parent_u;
        }
        else if (rank[u_parent_u] < rank[u_parent_v])
        {
            parent[u_parent_u] = u_parent_v;
        }
        else
        {
            parent[u_parent_v] = u_parent_u;
            rank[u_parent_u]++;
        }
    }
};

class Solution
{
public:
    vector<int> processQueries(int c, vector<vector<int>> &connections,
                               vector<vector<int>> &queries)
    {
        DSU dsu(c + 1);

        for (auto &p : connections)
        {
            dsu.UnionByRank(p[0], p[1]);
        }
        set<int> offline;
        unordered_map<int, vector<int>> comp;
        for (int i = 1; i <= c; i++) {
            int p = dsu.findParent(i);
            comp[p].push_back(i);
        }

        for (auto &a : comp) {
            sort(a.second.begin(), a.second.end());
        }
        vector<int> result;
        for (auto a : queries)
        {
            int first = a[0];
            int second = a[1];
            if (first == 1) {
                if( offline.find(second) == offline.end()) {
                    result.push_back(second);
                    offline.insert(second);
                    continue;
                }
                int p = dsu.findParent(second);
                vector<int>& nodes = comp[p];

                int i = lower_bound(nodes.begin(), nodes.end(), second) - nodes.begin();

                while (i < nodes.size() && offline.find(nodes[i]) != offline.end()) {
                    i++;
                }

                if (i == nodes.size()) result.push_back(-1);
                else result.push_back(nodes[i]);
            }
            if (first == 2)
                {
                    offline.insert(second);
                }
        }
        
        return result;
    }
};