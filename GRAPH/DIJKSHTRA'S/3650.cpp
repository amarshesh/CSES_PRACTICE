#include<bits/stdc++.h>
using namespace std;

class Solution {
public:
    int minCost(int n, vector<vector<int>>& edges) {
        
        vector<vector<pair<int, int>>> graph(n);
        for (auto& edge : edges) {
            int u = edge[0], v = edge[1], cost = edge[2];
            graph[u].emplace_back(v, cost);
            graph[v].emplace_back(u, 2*cost);
        }
        // now apply dikstra's algorithm
        vector<int> dist( n, INT_MAX);
        dist[0] = 0;
        priority_queue<pair<int, int> , vector<pair<int, int>>, greater<pair<int, int>>> pq;
        pq.emplace(0, 0); // {dist, node}  suru me rakh dunga..
        while( !pq.empty()){
            pair<int, int> top = pq.top();
            pq.pop();
            int d = top.first;
            int node = top.second;
            if( d > dist[node]) continue; // old entry
            for( auto & neighbor: graph[node]){
                int adjNode = neighbor.first;
                int edgeCost = neighbor.second;
                if( dist[node] + edgeCost < dist[adjNode]){
                    dist[adjNode] = dist[node] + edgeCost;
                    pq.emplace( dist[adjNode], adjNode);
                }
        }
    }
    // return the distanct to n -1  
        return dist[n - 1];
    }
};
