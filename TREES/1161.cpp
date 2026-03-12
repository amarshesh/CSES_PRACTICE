
#include<bits/stdc++.h>
using namespace std;

class TreeNode {
public:
    int val;
    TreeNode* left;
    TreeNode* right;
    TreeNode(int x) : val(x), left(NULL), right(NULL) {}
};

class Solution {
public:
    int maxLevelSum(TreeNode* root) {
        pair<int, int> minPair(INT_MIN, 0);
        queue<TreeNode*> q;
        q.push(root);
        minPair = make_pair(root->val, 1);
        while(!q.empty()){
            int len = q.size();
            int tempSum = 0;
            for(int i = 0;i < len; i++){
                TreeNode* node = q.front();
                q.pop();
                tempSum += node->val;
                if(node->left) q.push(node->left);
                if(node->right) q.push(node->right);
            }
            if(tempSum >= minPair.first){
                minPair.first = tempSum;
                minPair.second +=1;
            }
        }
        cout<<" Value "<<minPair.first<<" Index "<<minPair.second<<endl;
        return minPair.second+1;
    }
};