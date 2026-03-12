#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    long long getTotal( int n, unordered_map<long long, long long>& count ){
        if( n < 0 ) return 0;
        if( n == 0 ) return 1;
        long long ans = 0;
        while( n > 0 ){
            int digit = n % 10;
            ans += count[digit];
            n /= 10;
        }
        return ans;
    }
    bool isDigitorialPermutation(int n) {
        unordered_map<long  long , long long > count;
        count[0] = 1;   
        count[1] = 1; count[2] = 2; count[3] = 6;
        count[4] = 24; count[5] = 120; count[6] = 720;
        count[7] = 5040; count[8] = 40320; count[9] = 362880;
        long long ans = getTotal(n, count);
        bool isPerm = false;
        string str = to_string(ans);
        string temp = to_string(n);
        sort( str.begin(), str.end() );
        sort( temp.begin(), temp.end() );
        if( str == temp ) isPerm = true;
        return isPerm;
    }
}; 