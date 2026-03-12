#include<bits/stdc++.h>
using namespace std;

class Solution {
public:
    string reversePrefix(string s, int k) {
        if(k > s.length()) k = s.length();
        reverse(s.begin(), s.begin() + k);
        return s;
    }
};