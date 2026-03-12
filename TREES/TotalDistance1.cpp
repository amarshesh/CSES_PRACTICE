#include <bits/stdc++.h>
using namespace std;

vector<int> main (){
    int c = 6;
        vector<vector<int>> adj( c +1 );
        vector<vector<int>> connections = {{1,2},{2,3},{3,4},{4,5}};
        for( auto a: connections){
            adj[a[0]].push_back( a[1] );
            adj[a[1]].push_back( a[0] );
        }
        for (int i = 1; i <= c; ++i) sort(adj[i].begin(), adj[i].end());
        vector<vector<int>> queries = {{1,3},{2,1},{1,1},{2,2},{1,2}};
        vector<int> ans;
        set<int> offline;   
        for( auto a: queries){
            int first = a[0];
            int second = a[1];
            if( first == 1){ 
                if (offline.find(second) == offline.end()) {
                    ans.push_back(second);
                    continue;
            }
            queue<int> q;
            vector<int> visited(c + 1, 0);
            q.push(second);
            visited[second] = 1;
            int smallestOnline = INT_MAX;
            int found = -1;

            while (!q.empty()) {
                int node = q.front();
                q.pop();
                for (auto neigh : adj[node]) {
                    if (!visited[neigh]) {
                        visited[neigh] = 1;
                        if (offline.find(neigh) == offline.end()) {
                            smallestOnline = min(smallestOnline, neigh);
                        }else{
                            q.push(neigh);
                        }
                    }
                }
            }

            if (smallestOnline != INT_MAX){
                found = smallestOnline;
                offline.insert( found );
            }
            else{
                found = -1;
            }
            ans.push_back( found );
            }
            if( first == 2){  
                if( offline.find( second ) == offline.end() ){
                    offline.insert( second );
                }
            }
        }
        return ans;
}