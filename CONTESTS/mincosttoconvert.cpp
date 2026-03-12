#include<bits/stdc++.h>
using namespace std;
class Solution {
public:
    struct TrieNode { 
        struct TrieNode *children[26];
        bool end; 
    };

    struct TrieNode *getNode() {
        struct TrieNode *pNode =  new TrieNode;
        pNode->end = false;
        for (int i = 0; i < 26; i++)
            pNode->children[i] = NULL;
        return pNode;
    }

    void insert(TrieNode* root, string& str) {
        int len = str.length();
        struct TrieNode* curr = root;
        for(int i=0;i<str.length();i++) {
            int charidx = str[i] - 'a';
            if(curr->children[charidx] == NULL) {
                curr->children[charidx] = getNode();
            }
            else{
                TrieNode* nextNode = curr->children[charidx];
            }
            curr = curr->children[charidx];
        }
        curr->end=true;
    }

    map<pair<string,string>,int> getEdges(vector<string>& original, vector<string>& changed, vector<int>& cost){
        int m = original.size();

        map<pair<string,string>, int> edges;

        for(int i=0;i<m;i++){

            if(edges.count({original[i],changed[i]})!=0){
                int wt = edges[{original[i], changed[i]}];
                if(cost[i]<wt){
                    edges[{original[i],changed[i]}] = cost[i];
                }
            }
            else{
                edges[{original[i],changed[i]}] = cost[i];
            }
        }

        return edges;
    }

    vector<long> dp;
    struct TrieNode* originalTrie;
    struct TrieNode* changedTrie;
    long recurse(int curr, string& source, string& target, vector<vector<int>>& adj, map<string,int>& mapping){
        if(curr>=source.length()) return 0;

        if(dp[curr]!=-1) return dp[curr];

        long ans = 1e12;

        struct TrieNode* ot = originalTrie;
        struct TrieNode* ct = changedTrie;

        bool same = true;

        string s1 = "", s2 = "";

        for(int j=curr;j<source.length();j++){
            if(source[j]!=target[j]) same = false;
            if(same) ans = min(ans, recurse(j+1, source, target, adj, mapping));

            if(ot->children[source[j]-'a']==NULL || ct->children[target[j]-'a']==NULL) break;

            ot = ot->children[source[j]-'a'];
            ct = ct->children[target[j]-'a'];

            s1 += source[j];
            s2 += target[j];

            if(!ot->end || !ct->end) continue;

            int originalIdx = mapping[s1];
            int changedIdx = mapping[s2];

            if(adj[originalIdx][changedIdx]!=INT_MAX) {
                ans = min(ans, adj[originalIdx][changedIdx] + recurse(j+1, source, target, adj, mapping));
            }
        }

        return dp[curr] = ans;
    }

    long long minimumCost(string source, string target, vector<string>& original, vector<string>& changed, vector<int>& cost) {
        map<pair<string,string>,int> edges = getEdges(original, changed, cost);

        map<string,int> mapping;
        map<int,string> reverse_mapping;

        int cnt = 1;

        int sz = original.size();

        vector<vector<int>> adj(2*sz+1, vector<int>(2*sz+1, INT_MAX));

        for(int i=0;i<=2*sz;i++){
            for(int j=0;j<=2*sz;j++){
                if(i==j){
                    adj[i][j] = 0;
                }
            }
        }

        originalTrie = getNode();
        changedTrie = getNode();

        for(auto el:edges){

            string src = el.first.first;
            string dest = el.first.second;

            insert(originalTrie, src);
            insert(changedTrie, dest);

            int srcidx, destidx;

            if(mapping.count(src)>0){
                srcidx = mapping[src];
            }
            else{
                srcidx = cnt++;
                mapping[src] = srcidx;
                reverse_mapping[srcidx] = src;
            }

            if(mapping.count(dest)!=0){
                destidx = mapping[dest];
            }
            else{
                destidx = cnt++;
                mapping[dest] = destidx;
                reverse_mapping[destidx] = dest;
            }
            adj[srcidx][destidx] = el.second;
        }

        for(int k=1;k<cnt;k++){
            for(int i=1;i<cnt;i++){
                for(int j=1;j<cnt;j++){
                    if(adj[i][k]!=INT_MAX && adj[k][j]!=INT_MAX && adj[i][j] > (adj[i][k]+adj[k][j])){
                        adj[i][j] = adj[i][k] + adj[k][j];
                    }
                }
            }
        }

        dp.resize(source.length() + 1, -1);
        long ans = recurse(0, source, target, adj, mapping);

        return ans==1e12 ? -1 : ans;
    }
};