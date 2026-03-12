#include<bits/stdc++.h>
using namespace std;

class Solution {
public:
    long long minimumCost(string s, string t, int flipCost, int swapCost, int crossCost) {
        long long n = s.size();
        long long s0t1 = 0;
        long long s1t0 = 0;
        for( long long i = 0; i < n; i ++){
            if ( s[i] == '0' and t[i] == '1'){
                s0t1 ++;
            }else if( s[i] == '1' and t[i] == '0'){
                s1t0++;
            }else{
                continue;
            }
        }
        long long ans = 0;
        long long mini = min( s0t1, s1t0);
        ans += mini * min(  min(flipCost*2 , swapCost), min( 2*flipCost, crossCost)); 
        s0t1 -= mini;
        s1t0 -= mini;
        ans += ( s0t1 + s1t0) * flipCost;
        return ans;
    }
};

int main( ){
    Solution sol;
    long long ans = 0;
    ans =  sol.minimumCost("1100", "1001", 5, 3, 2);
    cout<<ans<<endl;
    return ans;
}