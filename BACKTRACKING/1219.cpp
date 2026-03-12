#include <bits/stdc++.h>
using namespace std;
class Solution
{
public:
    int maxiAns = INT_MIN;
    void dfs(vector<vector<bool>> &visited, vector<vector<int>> &grid, int i, int j, int n, int m, int &ans)
    {
        if (i >= n or i < 0 or j >= m or j < 0 or visited[i][j] or grid[i][j] == 0)
        {
            maxiAns = max(maxiAns, ans);
            return;
        }
        visited[i][j] = true;
        ans += grid[i][j];
        dfs(visited, grid, i + 1, j, n, m, ans);
        dfs(visited, grid, i - 1, j, n, m, ans);
        dfs(visited, grid, i, j + 1, n, m, ans);
        dfs(visited, grid, i, j - 1, n, m, ans);
        ans -= grid[i][j];
        visited[i][j] = false;
        return;
    }
    int getMaximumGold(vector<vector<int>> &grid)
    {
        int n = grid.size();
        int m = grid[0].size();
        vector<vector<bool>> visited(n, vector<bool>(m, false));
        int ans = 0;
        for (int i = 0; i < n; i++)
        {
            for (int j = 0; j < m; j++)
            {
                if (!visited[i][j] and grid[i][j] != 0)
                {
                    dfs(visited, grid, i, j, n, m, ans);
                }
            }
        }
        return maxiAns;
    }
};