#include<bits/stdc++.h>
using namespace std;
class Solution {
    public:
        void dfs( vector<vector<int>> & adj, int index, vector<bool> & visited, vector<int> & component){
            
            visited[index] = true;
            component.push_back( index);
            for( auto a: adj[index]){
                if( !visited[a]){
                    dfs( adj, a, visited, component);
                }
            }
        }
        vector<int> lexicographicallySmallestArray(vector<int>& nums, int limit) {
            // create a pair or vector value, index
            int n = nums.size();
            vector<pair<int,int>> arr;
            for( int i =0; i<n; i++){
                arr.push_back({nums[i], i});
            }
            sort(arr.begin(), arr.end());
            vector<vector<int>> adj(n);
            for( int i = 1; i< n; i++){
                if( abs( arr[i].first - arr[i-1].first) <= limit ){
                    adj[arr[i-1].second].push_back(arr[i].second);  // matlab ki undirected graph banega..
                    adj[arr[i].second].push_back(arr[i-1].second);
                }
            }
            vector<bool> visited(n, false);
            vector<int> ans( n, 0);
            for( int i = 0; i<n; i++){
                if( visited[i] == false){
                    vector<int> component;
                    dfs(  adj, i, visited, component);
                    // ab yha pe componenet me index aaya hai 
                    vector<int> values;
                    for( auto a: component) values.push_back(nums[a]);  // sb values me nums rakh diye hai 
                    sort( component.begin(), component.end());
                    sort( values.begin(), values.end());

                    for( int k = 0; k < component.size(); k++){
                        ans[component[k]] = values[k];
                    }
                }
            }
            return ans;
        }
};