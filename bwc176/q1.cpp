#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    string mapWordWeights(vector<string>& words, vector<int>& weights) {

        unordered_map<char, int> charWeight;
        for (int i = 0; i < 26; i++) {
            charWeight['a' + i] = weights[i];
        }
        unordered_map<char, int> reverseCharWeight;
        for (int i = 25; i >= 0; i--){
            reverseCharWeight['a' + i] = i;
        }

        string result;

        for (auto &word : words) {
            int sum = 0;
            for (auto &c : word) {
                sum += charWeight[c];
            }

            sum %= 26;
            result += reverseCharWeight['a' + sum];
        }
        return result;
    }
};


int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    if (!(cin >> n)) return 0;

    vector<string> words(n);
    for (int i = 0; i < n; i++) {
        cin >> words[i];
    }

    vector<int> weights(26);
    for (int i = 0; i < 26; i++) {
        cin >> weights[i];
    }

    Solution s;
    string ans = s.mapWordWeights(words, weights);
    cout << ans << "\n";

    return 0;
}