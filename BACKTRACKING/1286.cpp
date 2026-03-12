
#include<bits/stdc++.h>
using namespace std;
class CombinationIterator {
public:
    vector<string> res;
    int idx = 0;
    void backtracking( string & characters, int combinationLength, vector<char> & ans, int start){
        if(ans.size() == combinationLength){
            string s = "";
            for(auto &c : ans)
                s += c;
            res.push_back(s);
            return;
        }
        for(int i = start; i < characters.size(); i++){
            ans.push_back(characters[i]);
            backtracking(characters, combinationLength, ans, i + 1);
            ans.pop_back();
        }
    }
    CombinationIterator(string characters, int combinationLength) {
        vector<char> ans;
        backtracking(characters, combinationLength, ans, 0);
    }
    
    string next() {
        return res[idx++];
    }
    
    bool hasNext() {
        return idx < res.size();
    }
};

/**
 * Your CombinationIterator object will be instantiated and called as such:
 * CombinationIterator* obj = new CombinationIterator(characters, combinationLength);
 * string param_1 = obj->next();
 * bool param_2 = obj->hasNext();
 */