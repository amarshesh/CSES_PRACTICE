#include<bits/stdc++.h>
using namespace std;


int dfs( int len, int term, vector<int> & vs, int index){

    if( index + 1 >= vs.size()) return 1;
    if( term ){
        if( vs[index + 1] > vs[index]){
            len = 1 + dfs( len+1 ,!term, vs, index+1);
        }
        else {
            dfs( len, term, vs, index+1);
        }
    }else{

    }
    
}
int main(){
    int n; cin>>n;
    vector<int> vs(n);
    for( int i = 0; i<n; i++){
        int r; cin>>r; vs.push_back(r);
    }
    int maxLen = 0;
    for( int i = 0; i<n; i++){
        dfs( maxLen, true, vs, i);
        dfs( maxLen, false, vs, i);
        
    }

}