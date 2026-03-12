#include<bits/stdc++.h>
using namespace std;

int main (){
    int n; cin>>n;
    vector<int> vs(n);
    for( int i = 0; i<n; i++){
        cin>>vs[i];
    }
    int
    deque<int> dq;
    int i = 0; 
    while(i< n ){
        while( !dq.empty() and dq.front() < vs[i]){
                dq.pop_back();
        }

        if(!dq.empty() and dq.front() > vs[i] ){
            dq.clear();
            count++;
        }
    }
}