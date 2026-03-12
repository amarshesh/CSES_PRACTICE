#include <bits/stdc++.h>
using namespace std;

class Solution
{
public:
    int maxValid(int n, int m, int i, int j, vector<vector<char>> &matrix, vector<vector<int>> &dp)
    {
        int minHeight = INT_MAX;
        int ans = 0;
        
        for (int col = j; col < m; col++)
        {
            
            if (matrix[i][col] == '0')
                break;
            int height = 0;
            for (int row = i; row < n; row++)
            {
                if( dp[row][col] != -1){
                    height = dp[row][col];
                    break;
                }
                if (matrix[row][col] == '1')
                    height++;
                else
                    break;
            }
            minHeight = min(minHeight, height);
            dp[i][col] = height;
            int width = col - j + 1;
            ans = max(ans, width * minHeight);
        }

        return ans;
    }
    int maximalRectangle(vector<vector<char>> &matrix)
    {
        int n = matrix.size();
        int m = matrix[0].size();

        int ans = 0;
        vector<vector<int>> dp(n, vector<int>(m, -1)); 

        for (int i = n-1; i >=0; i--)
        {
            for (int j = m-1; j >=0; j--)
            {
                if (matrix[i][j] == '1')
                {
                    ans = max(ans, maxValid(n, m, i, j, matrix, dp)); 
                }
            }
        }

        return ans;
    }
};