    #include <bits/stdc++.h>
    using namespace std;

    class Solution {
    public:
        int n;
        void buildGraph(int first, int second,
                        vector<vector<int>>& edges,
                        vector<vector<int>>& adj,
                        vector<int>& indeg) {
            adj.assign(n + 1, {});
            indeg.assign(n + 1, 0);

            for (auto &e : edges) {
                if (e[0] == first && e[1] == second) continue;
                adj[e[0]].push_back(e[1]);
                indeg[e[1]]++;
            }
        }

        bool has_cycle(int first, int second, vector<vector<int>>& edges) {
            vector<vector<int>> adj;
            vector<int> indeg;
            buildGraph(first, second, edges, adj, indeg);

            queue<int> q;
            int cnt = 0;

            for (int i = 1; i <= n; i++) {
                if (indeg[i] == 0) q.push(i);
            }

            while (!q.empty()) {
                int u = q.front(); q.pop();
                cnt++;
                for (int v : adj[u]) {
                    if (--indeg[v] == 0)
                        q.push(v);
                }
            }
            return cnt != n;
        }

        bool singleParent(int first, int second, vector<vector<int>>& edges) {  // check karo agar indegree wagera jyada hya 1 se matlab locha hai ishme...
            vector<int> indeg(n + 1, 0);   
            for (auto &e : edges) {
                if (e[0] == first && e[1] == second) continue;
                indeg[e[1]]++;
                if (indeg[e[1]] > 1) return false;
            }
            return true;
        }

        bool oneRoot(int first, int second, vector<vector<int>>& edges) {
            vector<int> indeg(n + 1, 0);
            for (auto &e : edges) {
                if (e[0] == first && e[1] == second) continue;
                indeg[e[1]]++;
            }

            int roots = 0;
            for (int i = 1; i <= n; i++) {
                if (indeg[i] == 0) roots++;
            }
            return roots == 1;
        }

        bool reachable(int first, int second, vector<vector<int>>& edges) {
            vector<vector<int>> adj;
            vector<int> indeg;
            buildGraph(first, second, edges, adj, indeg);

            int root = -1;
            for (int i = 1; i <= n; i++) {
                if (indeg[i] == 0) {
                    root = i;
                    break;
                }
            }
            if (root == -1) return false;

            vector<bool> vis(n + 1, false);
            queue<int> q;
            q.push(root);
            vis[root] = true;
            int cnt = 0;

            while (!q.empty()) {
                int u = q.front(); q.pop();
                cnt++;
                for (int v : adj[u]) {
                    if (!vis[v]) {
                        vis[v] = true;
                        q.push(v);
                    }
                }
            }
            return cnt == n;
        }

        vector<int> findRedundantDirectedConnection(vector<vector<int>>& edges) {
            n = edges.size();
            vector<pair<int,int>> res;

            for (auto &a : edges) {
                int first = a[0];
                int second = a[1];

                if (!has_cycle(first, second, edges) &&
                    singleParent(first, second, edges) &&
                    oneRoot(first, second, edges) &&
                    reachable(first, second, edges)) {
                    res.push_back({first, second});
                }
            }
            return {res.back().first, res.back().second};
        }
    };

    int main() {
        Solution sol;
        vector<vector<int>> edges = {{2,1},{3,1},{4,2},{1,4}};
        vector<int> ans = sol.findRedundantDirectedConnection(edges);
        cout << ans[0] << " " << ans[1] << endl;
    }
