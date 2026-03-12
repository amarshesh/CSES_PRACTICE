#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int prefixConnected(vector<string>& words, int k) {
        int totalCount = 0;
        unordered_map<string, int> prefixCount;
        for( int i = 0; i < words.size(); i++) {
            int count = 0;
            int idx = - 1;
            bool flag = false;
            for (int j = i; j < words.size(); j++) {
                string prefix = words[j].substr(0, k);
                prefixCount[prefix]++;
                
                if (i != j && words[i].substr(0, k) == words[j].substr(0, k) and prefixCount.find(prefix) != prefixCount.end() and prefixCount[prefix] > 1) {
                    flag = true;
                }
            }
            if(flag)
                totalCount += 1;
            i = idx;
        }
        return totalCount;
    }
};
