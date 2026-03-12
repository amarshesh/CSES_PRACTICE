#include<bits/stdc++.h>
using namespace std; 
class Solution {
public:
    vector<int> sortByBits(vector<int>& arr) {
        priority_queue<pair<int,int>, vector<pair<int,int>>, greater<pair<int,int>>> pq;
        sort( arr.begin(), arr.end());
        for( auto x : arr){
            int c = 0;
            for( int i = 0; i < 32; i ++){
                if( x & ( 1 << i ) ) c++;
            }
            pq.push({c,x});
        }
        vector<int> ans;
        while(!pq.empty()){
            auto a = pq.top();
            pq.pop();
            ans.push_back(a.second);
        }
        return ans;
}
};


int main(){
    Solution s;
    vector<int> arr = {0,1,2,3,4,5,6,7,8};
    s.sortByBits(arr);
}