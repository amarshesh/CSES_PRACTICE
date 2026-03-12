#include<bits/stdc++.h>
using namespace std;

class Solution {
public:
    int left( int i, int j, int n, int m, vector<vector<int>>& grid){
        int total = 0;
        for( int col = j-1; col>=0; col--){
            if( grid[i][col] == 1){
                total++;
            }
        }
        return total;
    }
    int right( int i, int j, int n, int m, vector<vector<int>>& grid){
        int total = 0;
        for( int col = j+1; col<m; col++){
            if( grid[i][col] == 1){
                total++;
            }
        }
        return total;
    }
    int top( int i, int j, int n, int m, vector<vector<int>>& grid){
        int total = 0;
        for( int row = i-1; row>=0; row--){
            if( grid[row][j] == 1){
                total++;
            }
        }
        return total;
    }
    int down( int i, int j, int n, int m, vector<vector<int>>& grid){
        int total = 0;
        for( int row = i+1; row<n; row++){
            if( grid[row][j] == 1){

                total++;
            }
        }
        return total;
    }
    int countServers(vector<vector<int>>& grid) {
        int count = 0;
        int n = grid.size();
        int m = grid[0].size();
        vector<vector<pair<int,int>>> store(n, vector<pair<int,int>>(m, {0,0}));

        for( int i = 0; i<n; i++){
            for( int j = 0; j<m; j++){
                int leftn = left(i,j,n,m,grid);
                int rightn = right(i,j,n,m,grid);
                int topn = top(i,j,n,m,grid);
                int downn = down(i,j,n,m,grid);
                store[i][j] = { leftn + rightn, topn + downn };
            }
        }
        for( auto a: store){
            for( auto b: a){
                cout<<"("<<b.first<<","<<b.second<<") ";
            }
        }
        return count;
    }
};