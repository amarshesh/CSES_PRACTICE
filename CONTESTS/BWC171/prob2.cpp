#include<bits/stdc++.h>
using namespace std;
class Solution {
public:
    bool isPallindrome( string s){
        int i = 0; int j = s.size()-1;
        while( i <= j ){
            if( s[i] != s[j]) return false;
            i++;
            j--;
        }
        return true;
    }
    string findBinary(int n) {
        if (n == 0) return "0"; 
        string s = "";
        while (n > 0) {
            int bit = n % 2;      
            s += (bit + '0'); 
            n /= 2;                
        }
        reverse(s.begin(), s.end());
        return s;
    }
    vector<int> minOperations(vector<int>& nums) {
        vector<int> result;
        int mini = 0;
        for( auto a: nums){
            
            int temp = a;
            int temp2 = a;
            while( temp ){
                string bin = findBinary( temp --);
                if( isPallindrome( bin)){
                    break;
                }
            }
            while( temp2 < 5000 ){
                string bin = findBinary( temp2 ++);
                if( isPallindrome( bin)){
                    break;
                }
            }
            int abs1 = a - temp;
            int abs2 = temp2 - a;
            mini = min( abs1, abs2);
            result.push_back( mini-1 );
        }
        return result;
    }
};


int main( ){
    Solution sol;
    vector<int> nums;
    int n; cin>>n;
    for( int i = 0; i<n; i++){
        int x ; cin>>x;
        nums.push_back(x );
    }
    cout<<"Callign the minOperation "<<endl;
    vector<int> ans = sol.minOperations( nums);
    for( auto a: ans){
        cout<<a<<" ";
    }
    return 1;
}