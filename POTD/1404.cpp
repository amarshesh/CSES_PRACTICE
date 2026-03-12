#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    string addOne(string s) {
    int i = s.size() - 1;
    while (i >= 0 && s[i] == '1') {
        s[i] = '0';
        i--;
    }
    if (i >= 0) {
        s[i] = '1';
    } else {
        s = "1" + s;
    }
    return s;
}
string divideBy2(string s) {
    if (s.size() == 1) return "0";
    return s.substr(0, s.size() - 1);
}
    int numSteps(string s) {
        int steps = 0;
        while( s != "1"){
            if( s.back() == '1'){
               s = addOne( s );
            }
            else {
                s = divideBy2( s );
            }
            steps++;
        }
        return steps;
    }
};