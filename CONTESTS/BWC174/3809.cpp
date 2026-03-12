#include<bits/stdc++.h>
using namespace std;

class Solution {
public:
    vector<int> bestTower(vector<vector<int>>& towers, vector<int>& center, int radius) {
        int maxPower = 0;
        int index = -1;
        int first = center[0];
        int second = center[1];
        int xi = INT_MIN;
        int yi = INT_MIN;
        set<pair<int,int>> coords;
        for( int i = 0; i<towers.size() ; i++){
            int currentX = towers[i][0];
            int currentY = towers[i][1];
            int towerPower = towers[i][2];
            int manhattanDistance = abs(first - currentX) + abs(second - currentY);
            if( manhattanDistance <= radius){
                if( towerPower >= maxPower){
                    maxPower = towerPower;
                    if( towerPower == maxPower){
                         if( currentX > xi or currentX == xi and currentY < yi){
                             xi = currentX;
                             yi = currentY;
                             index = i;
                         }
                    }
                    else{
                        xi = currentX;
                        yi = currentY;
                        index = i;
                    }
                }
            }
        }
        if( index == -1){
            return {-1, -1};
        }
        return {towers[index][0], towers[index][1]};
    }
};
