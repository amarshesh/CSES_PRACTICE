#include<bits/stdc++.h>
using namespace std;
class Solution {
public:

    int count = 0 ;
    void backtracking(vector<int> & task, int st, int index, int currentSum, unordered_map<int,int> & mp ){
        if( index == task.size() and currentSum <= st  ){
            count++;
            return;
        }
        if( currentSum > st ) return;
        // pick the task if possible
        if( currentSum + task[index] <= st and mp[task[index]] == 0 ){
            mp[task[index]] = 1;
            backtracking( task, st, index + 1, currentSum + task[index], mp);
            mp[task[index]] = 0;
        }
        // not pick the task
        backtracking( task, st, index + 1, currentSum, mp);
    }
    int minSessions(vector<int>& task, int st) {
        unordered_map<int,int> mp;
        backtracking( task, st, 0, 0, mp);
        return count;
    }
}; 