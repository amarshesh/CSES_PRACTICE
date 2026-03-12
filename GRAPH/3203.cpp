#include<bits/stdc++.h>
using namespace std;
class Solution {
public:
    void dfs(int node, int p, int d, vector<vector<int>>&g, vector<int>&par, vector<int>&dep){
        par[node] = p;
        dep[node] = d;
        for(auto v: g[node]){
            if(v == p) continue;
            dfs(v,node,d+1,g,par,dep);
        }
    }
    int findDiameter(vector<vector<int>>& t, int n){
        int diam = 0;
        vector<int> par(n), dep(n);
        dfs(0,-1,0,t,par,dep);
        int far = max_element(dep.begin(), dep.end()) - dep.begin();
        dfs(far,-1,0,t,par,dep);
        diam = *max_element(dep.begin(), dep.end());
        return diam;
    }
    int minimumDiameterAfterMerge(vector<vector<int>>& edges1, vector<vector<int>>& edges2) {
        int n = int(edges1.size()) + 1;
        vector<vector<int>> t1(n); 
        for(auto &e: edges1){
            t1[e[0]].push_back(e[1]);
            t1[e[1]].push_back(e[0]);
        }
        int d1 = findDiameter(t1, n);

        int m = int(edges2.size()) + 1;
        vector<vector<int>> t2(m); 
        for(auto &e: edges2){
            t2[e[0]].push_back(e[1]);
            t2[e[1]].push_back(e[0]);
        }
        int d2 = findDiameter(t2, m);
    
        int r1 = (d1+1)/2;
        int r2 = (d2+1)/2;

        return max({d1, d2, r1 + r2 + 1});
    }
};