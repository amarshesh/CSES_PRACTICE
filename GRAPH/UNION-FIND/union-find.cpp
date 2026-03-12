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
