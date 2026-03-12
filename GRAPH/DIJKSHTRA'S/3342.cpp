#include<bits/stdc++.h>
using namespace std;
class Solution {
public:
    int minTimeToReach(vector<vector<int>>& moveTime) {
        int n = moveTime.size();
        int m = moveTime[0].size();
        priority_queue<tuple<int,int,int>, vector<tuple<int,int,int>>, greater<tuple<int,int,int>>> pq;
        vector<vector<long long>> dist(n, vector<long long>(m, INT_MAX));
        pq.push({0, 0, 0});
        dist[0][0] = 0;
        vector<int> dir = { -1, 0, 1, 0, -1};
        while( !pq.empty()){
            int d = get<0>(pq.top());
            int x = get<1>(pq.top());
            int y = get<2>(pq.top());
            pq.pop();
        }


    }
};


int main(){
    Solution sol;


}