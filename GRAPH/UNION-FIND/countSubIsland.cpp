#include<bits/stdc++.h>
using namespace std;
class Solution {
public:
    void dfs( int i, int j, int n, int m, unordered_map<int, vector<pair<int, int >>>& comp, vector<vector<int>>& grid){
        if( i <0 or j <0 or i>=n or j>=m or grid[i][j] == 0){
            return ;
        }   
        if( grid[i][j] == 1){
            grid[i][j] = 0;
            comp[i].push_back({i,j});
            dfs( i+1, j, n, m, comp, grid);
            dfs( i-1, j, n, m, comp, grid);
            dfs( i, j+1, n, m, comp, grid);
            dfs( i, j-1, n, m, comp, grid);
        }   
        return;
    }
    int countSubIslands(vector<vector<int>>& grid1, vector<vector<int>>& grid2) {
        
        unordered_map<int, vector<pair<int,int>>> comp;

        int n = grid1.size();
        int m = grid1[0].size();
        for( int i = 0; i<n; i++){
            for( int j =0; j<m; j++){
                if( grid1[i][j] == 1){
                    dfs( i, j, n, m, comp, grid1);
                }
            }
        }
        int n1 = grid2.size();
        int m1 = grid2[0].size();
        unordered_map<int, vector<pair<int,int>>> comp2;
        for( int i = 0; i<n1; i++){
            for( int j =0; j<m1; j++){
                if( grid2[i][j] == 1){
                    dfs( i, j, n1, m1, comp2, grid2);
                }
            }
        }

        // printing comp2
        for( auto a: comp2){
            int key = a.first;
            vector<pair<int,int>> &nodes = a.second;
            cout<<"Component "<<key<<": ";
            for( auto node: nodes){
                int x = node.first;
                int y = node.second;
                cout<<"("<<x<<","<<y<<") ";
            }
            // cout<<endl;
        }
        // print comp1
        for( auto a: comp){
            int key = a.first;
            vector<pair<int,int>> &nodes = a.second;
            cout<<"Component "<<key<<": ";
            for( auto node: nodes){
                int x = node.first;
                int y = node.second;
                cout<<"("<<x<<","<<y<<") ";
            }
            cout<<endl;
        }


       int count = 0;
       for( auto a: comp2){
            int key = a.first;
            vector<pair<int,int>> &nodes = a.second;
            bool isSubIsland = true;
            for( auto node: nodes){
                int x = node.first;
                int y = node.second;
                if( grid1[x][y] == 0){
                    isSubIsland = false;
                    break;
                }
            }
            if( isSubIsland == true){
                count++;
            }
       }
       cout<<"Count of Sub Islands: "<<count<<endl;
       return count;
    }
};