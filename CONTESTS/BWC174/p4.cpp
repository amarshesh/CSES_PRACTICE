#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    unordered_map<string, double> dijkstra( string & ending,
        string start,
        unordered_map<string, vector<pair<string, double>>> &adj
    ) {
        priority_queue<
            pair<double, string>,
            vector<pair<double, string>>,
            less<pair<double, string>>
        > pq;

        unordered_map<string, double> dist;

        pq.push({1.0, start});
        dist[start] = 1.0;

        while (!pq.empty()) {
            double currentAmount = pq.top().first;
            string currentCurrency = pq.top().second;
            pq.pop();

            if (currentAmount < dist[currentCurrency]) continue;

            for (auto &neighbor : adj[currentCurrency]) {
                string nextCurrency = neighbor.first;
                double rate = neighbor.second;
                double newAmount = currentAmount * rate;
                if (!dist.count(nextCurrency) || newAmount > dist[nextCurrency]) {
                    dist[nextCurrency] = newAmount;
                    pq.push({newAmount, nextCurrency});
                    ending = nextCurrency;
                }
            }
        }
        for( auto a: dist){
            cout<<a.first<<" "<<a.second<<endl;
        }   
        return dist;
    }
    unordered_map<string, double> dijkstra2(string start,unordered_map<string, vector<pair<string, double>>> &adj) {
        priority_queue< pair<double, string>,
            vector<pair<double, string>>,
            less<pair<double, string>>
        > pq;
        unordered_map<string, double> dist;
        pq.push({1.0, start});
        dist[start] = 1.0;
        while (!pq.empty()) {
            double currentAmount = pq.top().first;
            string currentCurrency = pq.top().second;
            pq.pop();

            if (currentAmount < dist[currentCurrency]) continue;

            for (auto &neighbor : adj[currentCurrency]) {
                string nextCurrency = neighbor.first;
                double rate = neighbor.second;
                double newAmount = currentAmount * rate;
                if (!dist.count(nextCurrency) || newAmount > dist[nextCurrency]) {
                    dist[nextCurrency] = newAmount;
                    pq.push({newAmount, nextCurrency});
                }
            }
        }
        return dist;
    }
    double maxAmount(
        string initialCurrency,
        vector<vector<string>> &pairs1,
        vector<double> &rates1,
        vector<vector<string>> &pairs2,
        vector<double> &rates2
    ) {
        unordered_map<string, vector<pair<string, double>>> adj1;

        for (int i = 0; i < pairs1.size(); i++) {
            string u = pairs1[i][0];
            string v = pairs1[i][1];
            double r = rates1[i];

            adj1[u].push_back({v, r});
            adj1[v].push_back({u, 1.0 / r});
        }
        string ending = "";
        double maxAmount1 = 0.0;
        double maxAmount2 = 0.0;
        unordered_map<string, double> st = dijkstra(ending, initialCurrency, adj1);
        unordered_map<string, vector<pair<string, double>>> adj2;
        for (int i = 0; i < pairs2.size(); i++) {
            string u = pairs2[i][0];
            string v = pairs2[i][1];
            double r = rates2[i];

            adj2[u].push_back({v, r});
            adj2[v].push_back({u, 1.0 / r});
        }
        unordered_map<string, double> st2 = dijkstra2(initialCurrency, adj2);
        return st[ending] * st2[initialCurrency];
        
    }
};
