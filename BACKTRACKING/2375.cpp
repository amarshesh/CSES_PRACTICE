#include<bits/stdc++.h>
using namespace std;
// class Solution {
// public:
//     void backtrack(unordered_map<int, int> & count, string & res, int ind, string & patt, vector<string> & ans ){
//         if( ind == patt.size()){
//             ans.push_back( res );
//             return ;
//         }
//         // meko dekhna hai agar i hai ya d hai 
//         if(patt[ind] == 'I'){
//             int currVal = res[ind]-0;
//             res.push_back(char(currVal+1));
//             while( count.find(currVal) == count.end() and currVal <=9){
//                 currVal ++;
//             }
//             count[currVal]++;
//             backtrack( count, res, ind + 1, patt, ans);
//             count[currVal]--;
//             res.pop_back();
//         }
//         else if ( patt[ind] == 'D'){
//             int currVal = res[ind]-0;
//             int curr = 0;
//             while( !res.empty() and currVal-1 >=1 and count[currVal-1] !=0){
//                 res.pop_back();
//                 currVal -=1;
//             }
//             count[currVal] +=1;
//             res.push_back( char(curr));
//             backtrack( count, res, ind + 1, patt , ans);
//             count[curr]--;
//             res.pop_back();
//         }
//  return ;
//     }
//     string smallestNumber(string pattern) {
       
//         string res = "1";
//         vector<string> ans;
//         unordered_map<int, int> count ;
//         count[1]++;
//         backtrack( count, res, 0, pattern, ans);
//         for( auto a: ans) cout<<a<<endl;
//         sort( ans.begin(), ans.end());

//         return ans[0];
//     }
// };

int main(){

    Solution sol;
    string s = sol.smallestNumber("DDIIDD");
    return 1;

}


class Solution {
public:
    string smallestNumber(string pattern) {
        string result = "";

        // Start building the sequence by calling the helper function
        buildSequence(0, 0, pattern, result);
        // Reverse the final result
        reverse(result.begin(), result.end());
        return result;
    }

    // Recursively build the sequence
    int buildSequence(int currentIndex, int currentCount, string pattern, string& result) {
        if (currentIndex != pattern.size()) {
            if (pattern[currentIndex] == 'I')
                // If 'I', increment the count and move to the next index
                buildSequence(currentIndex + 1, currentIndex + 1, pattern,
                              result);
            else
                // If 'D', keep the count and move to the next index
                currentCount = buildSequence(currentIndex + 1, currentCount,
                                             pattern, result);
        }

        result += to_string(currentCount + 1);
        // Return the next count for the sequence
        return currentCount + 1;
    }
};