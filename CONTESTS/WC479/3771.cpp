#include <bits/stdc++.h>
using namespace std;

#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    int binarySearch(vector<long long > & prefix, int idx, int hp, vector<int> & requirement) {
        int low = 0;
        int high = idx;
        int ans = idx; 
        
        while (low <= high) {
            int mid = low + (high - low) / 2;
            long long dmg = prefix[idx] - ( mid >0 ? prefix[ mid - 1 ] : 0);

            if (hp - dmg > requirement[idx]) {
                ans = mid - 1;
                high = mid - 1;
            } else {
                low = mid + 1;
            }
        }
        return ans; 
    }

    long long totalScore(int hp, vector<int>& damage, vector<int>& requirement) {
        int n = damage.size();

        vector<long long > prefix(n);
        prefix[0] = damage[0];
        for (int i = 1; i < n; i++) {
            prefix[i] = prefix[i - 1] + damage[i];
        }
        long long totalCount = 0;
        for (int j = 1; j < n; j++) {
            int bound = binarySearch(prefix, j, hp, requirement);
            totalCount += ( j - bound);
        }
        if( hp - prefix[0] >= requirement[0]) totalCount ++;
        return totalCount;
    }
};

int main() {
    Solution sol;
    vector<int> req = {4,2,5};
    vector<int> damage = {3,7,6};
    int hp = 11;

    cout << "Answer: " << sol.totalScore(hp, damage, req);
    return 0;
}
