#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int minimumIndex(vector<int>& capacity, int itemSize) {
        
        map<int,int> mp;
        for( int i=0;i<capacity.size();i++){
            if( mp.find(capacity[i]) != mp.end() ){
                continue;
            }
            mp[capacity[i]]  =  i ;
        }

        for( auto a: mp){
            if( a.first >= itemSize){
                return a.second;
            }
        }
        return -1;
    }
};

int main(){

}