#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<vector<pair<int,int>>> buildAdjList(vector<vector<int>>& grid) {
        int m = grid.size();
        int n = grid[0].size();
        int N = m * n;
        vector<vector<pair<int,int>>> adj(N);
        auto id = [&](int i, int j) {
            return i * n + j;
        };
        for (int i = 0; i < m; i++) {
            for (int j = 0; j < n; j++) {
                int u = id(i, j);

                if (j + 1 < n) {
                    int v = id(i, j + 1);
                    adj[u].push_back({v, grid[i][j + 1]});
                }
                if (i + 1 < m) {
                    int v = id(i + 1, j);
                    adj[u].push_back({v, grid[i + 1][j]});
                }
                for (int x = 0; x < m; x++) {
                    for (int y = 0; y < n; y++) {
                        if (grid[x][y] <= grid[i][j]) {
                            int v = id(x, y);
                            if (v != u) {
                                adj[u].push_back({v, 0});
                            }
                        }
                    }
                }
            }
        }

        return adj;
    }

    int minCost(vector<vector<int>>& grid, int k) {
        vector<vector<pair<int, int >>> adj = buildAdjList(grid);
        priority_queue< pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>> > pq;
        int m = grid.size();
        int n = grid[0].size();
        int N = m * n;
        vector<int> dist(N, INT_MAX);
        auto id = [&](int i, int j) {
            return i * n + j;
        };
        dist[id(0, 0)] = grid[0][0];
        pq.push({dist[id(0, 0)], id(0, 0)});
        while (!pq.empty()) {
            pair<int, int> top = pq.top();
            int d = top.first;
            int u = top.second;
            pq.pop();
            if (d > dist[u]) continue;

            for (auto& neighbor : adj[u]) {
                int v = neighbor.first;
                int weight = neighbor.second;
                if (dist[u] + weight < dist[v]) {
                    dist[v] = dist[u] + weight; 
                    pq.push({dist[v], v});
                }
            }
        }
        return dist[id(m - 1, n - 1)];
    }
};