    #include <bits/stdc++.h>
    using namespace std;
    class Solution
    {
    public:
        vector<vector<string>> res; 
        bool is_possible( vector<string> & temp){
            string top = temp[0];
            string left = temp[1];
            string right = temp[2];
            string bottom = temp[3];
            if( top[0] == left[0] and top[3] == right[0] and bottom[0] == left[3] and bottom[3] == right[3]) return true;
            else return false;
        }
        void backtrack(string word, vector<string> & words, vector<string> & temp){
            temp.push_back(word);
                if(is_possible( temp) ){
                    res.push_back(temp);
                    return ;
                }
                for(int i = 0; i< words.size(); i++){
                    temp.push_back(word);
                    if(word == words[i])   continue;  // agar same word hai to skip kar do
                    temp.push_back(words[i]);
                    backtrack(words[i], words, temp);
                    }
                    
                    temp.pop_back();
                    return ;
                
        }
        vector<vector<string>> wordSquares(vector<string> & words)
        {
            vector<vector<string>> res;
            vector<string> temp;
            for(int i = 0; i<words.size(); i++){
                backtrack(words[i], words,temp);
            }
            return res;
        }

    };

  