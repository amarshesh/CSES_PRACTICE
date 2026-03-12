#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    void dfs(vector<vector<int>> &graph, vector<bool> &visited, set<int> &suspicious, int u) {
        visited[u] = true;
        suspicious.insert(u);
        for (int v : graph[u]) {
            if (!visited[v]) {
                dfs(graph, visited, suspicious, v);
            }
        }
    }
    vector<int> remainingMethods(int n, int k, vector<vector<int>>& invocations) {
        vector<vector<int>> graph(n);
        for (auto &e : invocations) {
            graph[e[0]].push_back(e[1]);
        }

        vector<bool> visited(n, false);
        set<int> suspicious;
        dfs(graph, visited, suspicious, k);

        for (auto &e : invocations) {
            int u = e[0], v = e[1];
            if (suspicious.count(v) && !suspicious.count(u)) {
                vector<int> all;
                for (int i = 0; i < n; i++) all.push_back(i);
                return all;
            }
        }
        vector<int> ans;
        for (int i = 0; i < n; i++) {
            if (!suspicious.count(i)) {
                ans.push_back(i);
            }
        }
        return ans;
    }
};
