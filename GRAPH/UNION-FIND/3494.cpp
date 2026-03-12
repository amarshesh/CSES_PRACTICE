#include<bits/stdc++.h>
using namespace std;
class DSU{
    vector<int> parent, rank;
    public:
    DSU( int n){
        parent.resize(n+1);
        rank.resize(n, 0);
        for( int i =0; i<=n; i++){
            parent[i] = i;
        }
    }

    int findParent(int node){
        if( node == parent[node]){
            return node;
        }else 
        return parent[node] = findParent(parent[node]);
    }

    void UnionByRank( int u, int v){
        int u_parent_u = findParent(u);
        int u_parent_v = findParent(v);

        if( u_parent_u == u_parent_v){  // since ultimate parent are same..
            return ;
        }
        if( rank[u_parent_u] > rank[u_parent_v]){  // jishka kam hai rank udhke parent me add karo
            parent[u_parent_v] = u_parent_u;
        }else if( rank[u_parent_u] < rank[u_parent_v]){
            parent[u_parent_u] = u_parent_v;
        }else{
            parent[u_parent_v] = u_parent_u;
            rank[u_parent_u]++;
        }
    }
};

class Solution {
public:
    int intersection(vector<int> &a, vector<int> &b){
    unordered_map<int,int> count;
    unordered_set<int> seen;
    int totalVal = 0;

    for(int x : a) count[x]++;

    for(int x : b){
        if(count[x] > 0 && !seen.count(x)){
            totalVal++;
            seen.insert(x);
        }
    }
    return totalVal;
}
    int numberOfComponents(vector<vector<int>>& properties, int k) {
        int n = properties.size();
        int m = properties[0].size();
        DSU dsu = DSU(n);
        for(int i = 0; i<n; i ++){
            for( int j = i+1; j<n; j++)
            {
                if( i != j){
                    int common = intersection(properties[i], properties[j]);
                    if( common >= k){
                        dsu.UnionByRank(i, j);
                    }
                }
            }
        }
        unordered_set<int> uniqueParents;
        for( int i = 0; i<n; i++){
            uniqueParents.insert(dsu.findParent(i));
        }
        return uniqueParents.size();
}
};