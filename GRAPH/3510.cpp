// #include<bits/stdc++.h>
// using namespace std;
// class Solution {
// public:
//     void convertArray( vector<int> & nums, int index, int val ){
//         nums.erase( nums.begin() + index );
//         nums.erase( nums.begin() + index );
//         nums.insert( nums.begin() + index, val);
//     }
//     bool is_ascending( vector<int> & nums ){
//         for( int i = 1; i< nums.size(); i++ ){
//             if( nums[i] < nums[i-1] ){
//                 return false;
//             }
//         }
//         return true;
//     }
//     int minimumPairRemoval(vector<int>& nums) {
//     int totalCount = 0;
//     for( int i = 0; i< nums.size(); i++){
//         int mini = INT_MAX;
//         int index = 0;
//         for(int j = 1; j< nums.size()-1; j++){
//              if( mini < nums[j-1] + nums[j]){
//                 index = j -1;
//             }
//         }
//         int val = nums[index];
//         convertArray(nums, index, val);
//         if( is_ascending(nums)){
//             return totalCount;
//         }else totalCount ++;
//     }
//     return totalCount;
// }
// };

#include<bits/stdc++.h>
using namespace std;
class Solution {
public:
    int minimumPairRemoval(vector<int>& nums) {
    vector<int> temp = nums;
    reverse( temp.begin(), temp.end() );
    vector<int> prefixTemp( nums.size(), 0 );
    prefixTemp[0] = temp[0];
    for( int i = 1; i< temp.size(); i++ ){
       prefixTemp[i] = temp[i] + prefixTemp[i-1];
    }
    reverse( prefixTemp.begin(), prefixTemp.end() );

    int totalCount = 0;
    int n = nums.size();
    for( int i = 0; i< nums.size()-1; i++){
        if( nums[i] < prefixTemp[i+1] ){
            totalCount += ( n - i - 1 );
        }
    }
    return totalCount;
}
};