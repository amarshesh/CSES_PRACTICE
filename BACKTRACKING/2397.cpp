#include<bits/stdc++.h>
using namespace std;



class Solution {
public:
    int maxi = INT_MIN;
    void findMaxi(vector<int> & cols, vector<vector<int>> & mat, int n, int m ){
        int totalCount = 0;
        for( int i = 0; i <n; i ++){
            bool invalid = true;
            for(int j = 0; j<m; j++){
                if( mat[i][j] == 1) {
                    for( int ind = 0; ind<cols.size(); ind++){
                        if( j != ind){
                            invalid = false;
                            break;
                        }
                    }
                }
                if( !invalid ){
                    totalCount ++;
                }
            }
            maxi = max( totalCount, maxi);
        }
        return ;
    }
    void dfs(int numSelect, int index, vector<vector<int>>& mat,int n, int m,vector<int>& cols) {
        if (numSelect == 0) {
            findMaxi(cols, mat, n, m);
            return;
        }
        if (index >= m) return;
        if (m - index < numSelect) return;
        dfs(numSelect, index + 1, mat, n, m, cols);
        cols.push_back(index);
        dfs(numSelect - 1, index + 1, mat, n, m, cols);
        cols.pop_back();
}


    int maximumRows(vector<vector<int>>& matrix, int numSelect) {
        // let say i need to select numsSelect number of columns ..... available from the input that would i.e 
        //  { c1, c2,c4} apply check method with all rows, 
        // gaain other { c3, c4, c5} then check other methdos with all rows
        // where ever i a m getting the maximum value i will return max....
    maxi = 0;   // IMPORTANT reset

    int n = matrix.size(); 
    int m = matrix[0].size();

    vector<int> cols;   // can improve later
    dfs(numSelect, 0, matrix, n, m, cols);

    return maxi;
}

};
int main(){

}