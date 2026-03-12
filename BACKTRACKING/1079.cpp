#include<bits/stdc++.h>
using namespace std;
class Solution {
public:
    int maxSize = INT_MIN;
    void backtracking(string & tiles, unordered_set<string> & mp, string temp, vector<bool> & used){
        mp.insert( temp);
        for( int i = 0; i < tiles.size(); i ++){
             if( used[i] == false){
                used[i] =  true;
                backtracking( tiles, mp, temp + tiles[i], used);
                used[i] = false;
             }
        }
    }
    int numTilePossibilities(string tiles) {
        unordered_set<string> count;
        vector<bool> used( tiles.size()+1, false);
        string temp = "";
        backtracking( tiles, count , temp, used);
        return count.size()-1;
    }
};
