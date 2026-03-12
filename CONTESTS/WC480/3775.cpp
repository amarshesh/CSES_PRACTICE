#include <bits/stdc++.h>
using namespace std;

class Soluiton {
public:
    string reverseWords(string s) {
        string res = "";
        int countOdd = 0;
        vector<pair<string, int>> words;

        for (char a : s) {
            if (a == ' ') {
                if (!res.empty()) {
                    words.push_back({res, countOdd});
                    res = "";
                    countOdd = 0;
                }
            } else {
                if (a == 'a' || a == 'e' || a == 'i' || a == 'o' || a == 'u')
                    countOdd++;
                res += a;
            }
        }

        // last word
        if (!res.empty())
            words.push_back({res, countOdd});

        int firstCount = words[0].second;

        for (int i = 1; i < words.size(); i++) {
            if (words[i].second == firstCount) {
                reverse(words[i].first.begin(), words[i].first.end());
            }
        }

        string result = "";
        for (int i = 0; i < words.size(); i++) {
            result += words[i].first;
            if (i != words.size() - 1)
                result += " ";
        }

        return result;
    }
};

int main() {
    Soluiton sol;
    string str = "book is nice";
    cout << sol.reverseWords(str);
}
