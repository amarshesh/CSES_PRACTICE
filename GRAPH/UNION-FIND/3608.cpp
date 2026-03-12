#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    void dfs(int u, vector<vector<pair<int,int>>> &adj, vector<int> &vis, int givenTime) {
        vis[u] = 1;
        for (auto &p : adj[u]) {
            int v = p.first;
            int time = p.second;
            if (!vis[v] && time <= givenTime) {
                dfs(v, adj, vis, givenTime);
            }
        }
    }

    int countComponent(int n, vector<vector<pair<int,int>>> &adj, int time) {
        vector<int> vis(n, 0);
        int component = 0;
        for (int i = 0; i < n; i++) {
            if (!vis[i]) {
                dfs(i, adj, vis, time);
                component++;
            }
        }
        return component;
    }

    int minTime(int n, vector<vector<int>>& edges, int k) {
        int low = 0;
        int high = 0;
        for (auto &a : edges) {
            high = max(high, a[2]);
        }
        vector<vector<pair<int,int>>> adj(n);
        for (auto &a : edges) {
            int u = a[0], v = a[1], time = a[2];
            adj[u].push_back({v, time});
            adj[v].push_back({u, time});
        }
        int ans = -1;
        while (low <= high) {
            int mid = low + (high - low) / 2;
            int comp = countComponent(n, adj, mid);
            if (comp <= k) {
                ans = mid;
                high = mid - 1;
            } else {
                low = mid + 1;
            }
        }
        return ans;
    }
};
