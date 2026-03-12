#include<bits/stdc++.h>
using namespace std;

int bre;
int len;

bool canSurvive( int i, int j, int health,  vector<vector<int>> & dungeon){
    if ( i >= bre or j >= len) return false;

    health += dungeon[i][j];
     
    if( health <=0) return false;

    if( i == bre and j == len){
        return true;
    }
    return canSurvive( i +1, j, health, dungeon) || canSurvive( i, j+1, health, dungeon);
}
int main( ){

    
    int n ; cin>>n;
    len = n;
    bre = n;
    vector<vector<int>> dungeon;
    for( int i = 0;i <n; i++){
        vector<int> temp;
        for( int j = 0; j<n; j++){
            int k; cin>>k;
            temp.push_back( k);
        }
        dungeon.push_back(temp);
    }

    int l = 1; int r = 4 * 1e4;
    int result = INT_MAX;
    while( l <= r ){
        int mid = l + ( r - l )/2;

        if( canSurvive( 0, 0,mid, dungeon)){
            r  = mid - 1;
            result  = min( result, r );

        }else{
            l = mid + 1;
        }

    }
    cout<<result;
}