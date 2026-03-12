#include<bits/stdc++.h>
using namespace std;
class Solution {
public:
    int dfs( int i, int j, int n, int m, vector<vector<int>>& grid, vector<vector<bool>>& visited){
        if( i>=n or i<0 or j>=m  or j <0 or visited[i][j] or grid[i][j] == 0){
            return 0;
        }   
        visited[i][j] = true;
        int sum = grid[i][j];
        sum += dfs( i+1, j, n, m, grid, visited);
        sum += dfs( i-1, j, n, m, grid, visited);
        sum += dfs( i, j+1, n, m, grid, visited);
        sum += dfs( i, j-1, n, m, grid, visited);
        return sum;
    }
    int countIslands(vector<vector<int>>& grid, int k) {
        int n = grid.size();
        int m = grid[0].size();
        int totalSum = 0;
        vector<vector<bool>> visited(n, vector<bool>(m, false));
        int islandCount = 0;
        for( int i = 0; i<n; i++){
            for( int j = 0; j<m; j++){
                if(grid[i][j] == 1 && !visited[i][j]){
                    totalSum = dfs( i, j, n, m, grid, visited);
                    if( totalSum % k == 0){
                        islandCount++;
                    }
                }
            }
        }
        return islandCount;
    }
};