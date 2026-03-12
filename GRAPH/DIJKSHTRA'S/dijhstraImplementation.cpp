#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<int> dijkstra(int n, vector<vector<int>> &edges, int src) {
        vector<vector<pair<int,int>>> adj(n);
        for (auto &e : edges) {
            int u = e[0], v = e[1];
            adj[u].push_back({v, 1});
            adj[v].push_back({u, 1});
        }

        priority_queue<pair<int,int>, vector<pair<int,int>>, greater<>> pq;
        vector<int> dist(n, INT_MAX);
        dist[src] = 0;
        pq.push({0, src});
        while (!pq.empty()) {
            pair<int,int> top = pq.top();
            int d = top.first;  
            int node = top.second;
            pq.pop();
            if (d > dist[node]) continue;
            for (auto &nbr : adj[node]) {
                int next = nbr.first;
                int w = nbr.second;
                if (dist[node] + w < dist[next]) {
                    dist[next] = dist[node] + w;
                    pq.push({dist[next], next});
                }
            }
        }
        return dist;
    }
};
