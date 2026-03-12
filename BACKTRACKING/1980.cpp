#include<bits/stdc++.h>
using namespace std;
class Solution {
public:
    void backtracking( unordered_set<string> & s, int len, string & temp){
        if( temp.size() == len ){
            s.insert( temp );
            return ;
        }
            temp += '0';
            backtracking(s, len, temp);
            temp.pop_back();
            temp += '1';
            backtracking( s, len, temp);
            temp.pop_back();
    }

    string findDifferentBinaryString(vector<string>& nums) {
        unordered_set<string> s;
        int len = nums[0].size();
        string temp ="";
        backtracking(s, len, temp);
        unordered_set<string> given(nums.begin(), nums.end());
        for (auto &a : s) {
            if (given.find(a) == given.end()) {
                return a;
            }
        }

        return "";
    }
};

int main(){

}