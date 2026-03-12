#include<bits/stdc++.h>
using namespace std;

class Solution {
public:

    bool isPrime(long long n) {
        if (n <= 1) return false;
        if (n <= 3) return true;
        if (n % 2 == 0 || n % 3 == 0) return false;

        for (long long i = 5; i * i <= n; i += 6) {  // 5 se bada koi bhi number utnana padega bro 
            if (n % i == 0 || n % (i + 2) == 0)
                return false;
        }
        return true;
    }

    bool completePrime(int n) {

        string res = to_string(n);
        int len = res.size();

        // Prefix check
        string temp = "";
        for (int i = 0; i < len; i++) {
            temp += res[i];
            int val = stoi(temp);
            cout << "From sidha " << val << endl;
            if (!isPrime(val)) return false;
        }

        // Suffix check
        for (int i = 0; i < len; i++) {
            string suf = res.substr(i);
            int val = stoi(suf);
            cout << "From ulta " << val << endl;
            if (!isPrime(val)) return false;
        }

        return true;
    }
};

int main() {
    Solution sol;
    int n;
    cin >> n;

    if (sol.completePrime(n)) 
        cout << "Complete Prime Number\n";
    else 
        cout << "Not a Complete Prime Number\n";

    return 0;
}
