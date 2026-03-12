
#include <bits/stdc++.h\>
using namespace std;
class Solution {
public:
    int dfs(vector<bool> & visited, vector<vector<pair<int, int>>> & graph, int parentFactor, int node){
        if( graph[node].size() == 0 ){
            return parentFactor;
        }
        for( auto &neighbour : graph[node] ){
            int target = neighbour.first;
            int factor = neighbour.second;
            if( !visited[target]){
                visited[target] = true;
                
                parentFactor = dfs(visited, graph, parentFactor, target);
            }
        }
        return parentFactor;
    }
    vector<int> baseUnitConversions(vector<vector<int>>& conversions) {
        int n = conversions.size()+1;
        vector<vector<pair<int, int>>> graph(n);
        for( auto conversion : conversions ){
            int source = conversion[0];
            int target = conversion[1];
            int factor = conversion[2];
            graph[source].push_back({target, factor});
    }
        vector<int> res;
        vector<bool> visited(n, false);
        for( int i = 0; i < n; i++ ){
            if( !visited[i] ){
                res.push_back(dfs(visited, graph, conversions[i][2], i ));
            }
        }
        return res;
    }
};

