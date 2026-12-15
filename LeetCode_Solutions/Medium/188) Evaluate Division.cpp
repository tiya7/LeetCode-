class Solution {
public:
    vector<double> calcEquation(vector<vector<string>>& equations, vector<double>& values, vector<vector<string>>& queries) {
        
    }
};
class Solution {
public:
    unordered_map<string, vector<pair<string, double>>> adj;

    double dfs(string src, string dest, unordered_set<string>& visited) {
        if (adj.find(src) == adj.end() || adj.find(dest) == adj.end())
            return -1.0;

        if (src == dest)
            return 1.0;

        visited.insert(src);

        for (auto p : adj[src]) {
            string next = p.first;
            double value = p.second;

            if (visited.find(next) == visited.end()) {
                double ans = dfs(next, dest, visited);

                if (ans != -1.0)
                    return value * ans;
            }
        }

        return -1.0;
    }

    vector<double> calcEquation(vector<vector<string>>& equations, vector<double>& values, vector<vector<string>>& queries) {
        for (int i = 0; i < equations.size(); i++) {
            string a = equations[i][0];
            string b = equations[i][1];

            adj[a].push_back({b, values[i]});
            adj[b].push_back({a, 1.0 / values[i]});
        }

        vector<double> ans;

        for (auto q : queries) {
            unordered_set<string> visited;
            ans.push_back(dfs(q[0], q[1], visited));
        }

        return ans;
    }
};